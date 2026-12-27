// SPDX-License-Identifier: GPL-3.0-only

#include "game/addresses.hpp"
#include "game/device_switch.hpp"
#include "game/interface.hpp"
#include "nvse/PluginAPI.h"
#include "support/log.hpp"
#include "support/modules.hpp"

namespace {

constexpr char kMainPollName[] = "input poll call";
constexpr char kWarningPollName[] = "missing content warning's input poll call";

char gMessage[1024]; // shown at the main menu
bool gHooksChecked;
bool gOn;

void TurnOff(const char* reason) {
    gOn = false;
    wsprintfA(gMessage, "Input Hotswitch is off: %s", reason);
    Log("%s\n", gMessage);
}

void DescribeOwner(uintptr_t target, char (&owner)[MAX_PATH]) {
    if (!target)
        lstrcpyA(owner, "unknown");
    else if (!ModuleNameAt(target, owner, sizeof(owner)))
        wsprintfA(owner, "code at 0x%08X, outside any DLL", target);
}

bool InstallHook(uintptr_t call, const char* name) {
    const uintptr_t target = game::PollTarget(call);
    if (!target) {
        Log("No %s at 0x%08X\n", name, call);
        return false;
    }
    if (target != addr::kUpdateValues) {
        char owner[MAX_PATH];
        DescribeOwner(target, owner);
        Log("The %s was already changed by %s: calling on to it\n", name, owner);
    }
    game::HookPoll(call);
    return true;
}

void InstallHooks() {
    if (!InstallHook(addr::kMainPollCall, kMainPollName)) {
        TurnOff("another plugin removed the game code it hooks.");
        return;
    }
    gOn = true;
    game::FixNamelessTiles();
    InstallHook(addr::kWarningPollCall, kWarningPollName);
}

// shortcut: a plugin that keeps our hook's address but never calls it isn't detected; count hook calls if one does.
bool HookLost(uintptr_t call, const char* name, char (&owner)[MAX_PATH]) {
    const uintptr_t target = game::PollTarget(call);
    const uintptr_t hook = game::PollHook(call);
    if (target == hook)
        return false;
    DescribeOwner(target, owner);
    if (!RefersTo(target, hook))
        return true;
    Log("The %s was changed by %s, which keeps this plugin's hook to call on to\n", name, owner);
    return false;
}

void CheckHooks() {
    char owner[MAX_PATH];
    if (HookLost(addr::kMainPollCall, kMainPollName, owner)) {
        char reason[512];
        wsprintfA(reason, "another plugin replaced its hook.\n\nChanged by: %s", owner);
        TurnOff(reason);
    }
    if (HookLost(addr::kWarningPollCall, kWarningPollName, owner))
        Log("The %s was changed by %s: no switching in that box\n", kWarningPollName, owner);
}

void OnMessage(NVSEMessagingInterface::Message* msg) {
    if (msg->type != NVSEMessagingInterface::kMessage_MainGameLoop)
        return;
    if (!gHooksChecked) { // not in DeferredInit: other plugins may still patch there
        gHooksChecked = true;
        if (gOn)
            CheckHooks();
        // Without switching, what the message says is right.
        if (gOn && !game::RemovePadConnectedMessage())
            Log("The gamepad connected message was changed by another plugin: leaving it\n");
        Log("Gamepad connected: %s, bDisable360Controller: %d, JIP LN: %s\n", game::PadConnected() ? "yes" : "no",
            game::PadDisabled(), GetModuleHandleA("jip_nvse.dll") ? "yes" : "no");
        Log("Hooks checked at the main menu: device switching %s\n", gOn ? "on" : "off");
    }
    if (*gMessage && game::ShowMessage(gMessage))
        *gMessage = 0;
}

} // namespace

EXTERN_DLL_EXPORT bool NVSEPlugin_Query(const NVSEInterface* nvse, PluginInfo* info) {
    info->infoVersion = PluginInfo::kInfoVersion;
    info->name = "Input Hotswitch";
    info->version = PLUGIN_VERSION;
    return !nvse->isEditor && nvse->runtimeVersion == 0x040020D0; // 1.4.0.525
}

EXTERN_DLL_EXPORT bool NVSEPlugin_Load(NVSEInterface* nvse) {
    OpenLog();
    Log("Input Hotswitch %u.%u.%u, runtime 0x%08X\n", PLUGIN_VERSION / 100, PLUGIN_VERSION / 10 % 10,
        PLUGIN_VERSION % 10, nvse->runtimeVersion);
    InstallHooks();
    auto* messaging = static_cast<NVSEMessagingInterface*>(nvse->QueryInterface(kInterface_Messaging));
    if (!messaging || !messaging->RegisterListener(nvse->GetPluginHandle(), "NVSE", OnMessage))
        Log("No NVSE messaging: the hooks won't be checked after other plugins load\n");
    return true;
}

BOOL WINAPI DllMain(HANDLE, DWORD, LPVOID) {
    return TRUE;
}
