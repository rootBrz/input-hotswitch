#include "game/interface.hpp"

#include <cstddef>
#include <cstdint>
#include <initializer_list>

#include "game/addresses.hpp"
#include "game/memory.hpp"
#include "shared/SafeWrite/SafeWrite.hpp"

namespace game {

namespace {

bool Calls(uintptr_t call, uintptr_t function) {
    return At<uint8_t>(call) == 0xE8 && HookUtils::GetRelJumpAddr(call) == function;
}

struct UserOption {
    uint8_t unk00[0x14];
    int32_t value;
    uint8_t unk18[0x14];
    uintptr_t onChange;
};
static_assert(offsetof(UserOption, value) == 0x14);
static_assert(offsetof(UserOption, onChange) == 0x2C);

struct UserOptionArray {
    void* vtable;
    UserOption** items;
    uint32_t count;
};

struct StartMenu {
    uint8_t unk000[0x114];
    uint8_t optionRows[0xB8]; // ListBox, larger than it really is
    void* rumbleRow;          // Tile, only valid while the Controls page is filled in
    int32_t enabledTrait;
};
static_assert(offsetof(StartMenu, rumbleRow) == 0x1CC);
static_assert(offsetof(StartMenu, enabledTrait) == 0x1D0);

int __cdecl CompareTileName(const char* name, const char* wanted) {
    if (!name)
        return 1; // no match
    return CdeclCall<int>(addr::kStringCompare, name, wanted);
}

} // namespace

bool ShowMessage(const char* text) {
    // Text, icon, title, callback, first result, context (23: as the ShowMessage command), opacity, width, buttons.
    return CdeclCall<bool>(addr::kCreateMessageMenu, text, nullptr, nullptr, nullptr, 0, 23, 0.0f, 0.0f, "OK", nullptr);
}

bool RemovePadConnectedMessage() {
    if (!Calls(addr::kPadConnectedMessageCall, addr::kCreateMessageMenu))
        return false;
    HookUtils::PatchMemoryNop(addr::kPadConnectedMessageCall, 5);
    return true;
}

void FixNamelessTiles() {
    for (const uintptr_t call : {addr::kButtonNameCompareCall, addr::kShortcutNameCompareCall}) {
        if (Calls(call, addr::kStringCompare)) // Stewie's Tweaks may have fixed it already
            HookUtils::WriteRelCall(call, CompareTileName);
    }
}

InterfaceManager* InterfaceManager::GetSingleton() {
    return At<InterfaceManager*>(addr::kInterfaceManager);
}

void InterfaceManager::SetPadDisabled(bool disabled) {
    ThisCall(addr::kSetPadDisabled, this, disabled);
}

void RefreshPadOption(bool pad) {
    auto* menu = At<StartMenu*>(addr::kStartMenu);
    if (!menu)
        return;
    const auto& options = At<UserOptionArray>(addr::kSettingOptions);
    for (uint32_t i = 0; i < options.count; ++i) {
        UserOption* option = options.items[i];
        if (option->onChange != addr::kPadOptionChanged)
            continue;
        option->value = pad;
        void* row = ThisCall<void*>(addr::kGetTileFor, menu->optionRows, &option);
        if (!row) // another page is open
            return;
        ThisCall(addr::kDisplayOption, menu, option, row);
        if (menu->rumbleRow)
            ThisCall(addr::kTileSetInt, menu->rumbleRow, menu->enabledTrait, static_cast<int>(pad));
        return;
    }
}

void RefreshActivatePrompt() {
    CdeclCall(addr::kRefreshInfoForRef);
}

bool PadConnected() {
    return At<bool>(addr::kPadConnected);
}

bool PadDisabled() {
    return At<bool>(addr::kPadDisabled);
}

} // namespace game
