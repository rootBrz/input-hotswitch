#include "game/device_switch.hpp"

#include "game/addresses.hpp"
#include "game/input_globals.hpp"
#include "game/interface.hpp"
#include "game/memory.hpp"
#include "game/touched.hpp"
#include "shared/SafeWrite/SafeWrite.hpp"

namespace game {

namespace {

HookUtils::CallDetour gMainPoll;
HookUtils::CallDetour gWarningPoll;

void SwitchTo(bool pad, OSInputGlobals* input) {
    // The engine only ends rumble while the pad is active.
    input->StopRumble();
    InterfaceManager::GetSingleton()->SetPadDisabled(!pad);
    RefreshPadOption(pad);
    RefreshActivatePrompt();
}

// Switches before anything has used the input, so the press that causes the switch still counts.
void PollInput(HookUtils::CallDetour& poll, OSInputGlobals* input) {
    ThisCall(poll.GetOverwrittenAddr(), input);

    if (!InterfaceManager::GetSingleton() || !PadConnected())
        return;

    const auto& pad = At<XINPUT_STATE>(addr::kPolledPad).Gamepad;

    const bool wasPad = !PadDisabled();
    bool usePad = wasPad;
    // The pad wins: scripts may turn its buttons into key presses.
    if (PadTouched(pad))
        usePad = true;
    else if (KeyboardTouched(input->keys) || MouseTouched(input->mouse))
        usePad = false;

    if (usePad != wasPad)
        SwitchTo(usePad, input);

    // Every frame: at launch the poll doesn't know the option yet.
    At<bool>(addr::kPadActive) = usePad;
    // The engine ignores the Vibration setting here.
    input->rumbleOn = usePad && At<bool>(addr::kRumbleSetting);
}

void __fastcall MainPoll(OSInputGlobals* input) {
    PollInput(gMainPoll, input);
}

void __fastcall WarningPoll(OSInputGlobals* input) {
    PollInput(gWarningPoll, input);
}

} // namespace

uintptr_t PollTarget(uintptr_t call) {
    return At<uint8_t>(call) == 0xE8 ? HookUtils::GetRelJumpAddr(call) : 0;
}

uintptr_t PollHook(uintptr_t call) {
    return reinterpret_cast<uintptr_t>(call == addr::kMainPollCall ? MainPoll : WarningPoll);
}

void HookPoll(uintptr_t call) {
    if (call == addr::kMainPollCall)
        gMainPoll.WriteRelCall(call, MainPoll);
    else
        gWarningPoll.WriteRelCall(call, WarningPoll);
}

} // namespace game
