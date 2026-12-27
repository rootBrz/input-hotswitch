// Fallout NV 1.4.0.525
#pragma once

#include <cstdint>

namespace addr {

constexpr uintptr_t kPolledPad = 0x011F35A8;        // XINPUT_STATE, polled even with the pad disabled
constexpr uintptr_t kPadActive = 0x011F35C8;        // bool: gameplay reads the pad
constexpr uintptr_t kPadConnected = 0x011D8A84;
constexpr uintptr_t kPadDisabled = 0x011D8C50;      // bool: bDisable360Controller:Interface
constexpr uintptr_t kRumbleSetting = 0x011E0854;    // bool: bGamePadRumble:Controls
constexpr uintptr_t kInterfaceManager = 0x011D8A80;
constexpr uintptr_t kStartMenu = 0x011DAAC0;        // StartMenu*: the main and pause menu, null when closed
constexpr uintptr_t kSettingOptions = 0x011DAB50;   // BSSimpleArray<StartMenu::UserOption*>

constexpr uintptr_t kCreateMessageMenu = 0x00703E80;
constexpr uintptr_t kSetPadDisabled = 0x00719740;
constexpr uintptr_t kTileSetInt = 0x00700320;
constexpr uintptr_t kGetTileFor = 0x007A22D0;        // ListBox<StartMenu::Option*>
constexpr uintptr_t kPadOptionChanged = 0x007D2FC0;  // callback of the Xbox 360 Controller option
constexpr uintptr_t kDisplayOption = 0x007D4CE0;     // StartMenu
constexpr uintptr_t kRefreshInfoForRef = 0x00778B10;
constexpr uintptr_t kStopRumble = 0x00A25810;
constexpr uintptr_t kUpdateValues = 0x00A23010;      // the input poll

// Calls to kUpdateValues. The function itself also runs in intro movies, before the interface is built.
constexpr uintptr_t kMainPollCall = 0x0086F39E;    // Main::OnIdle_PollControls
constexpr uintptr_t kWarningPollCall = 0x007040FC; // Interface::CreateModalMessageMenu, a loop of its own

// InterfaceManager::Idle, when a gamepad is plugged in: call to kCreateMessageMenu, result unused
constexpr uintptr_t kPadConnectedMessageCall = 0x0070C5E2;

constexpr uintptr_t kStringCompare = 0x00408B20; // strcmp
// Calls to kStringCompare with a tile's name, run for every tile when the device changes
constexpr uintptr_t kButtonNameCompareCall = 0x007195D1;   // "xbox_button"
constexpr uintptr_t kShortcutNameCompareCall = 0x007195EB; // "PCShortcutLabel"

} // namespace addr
