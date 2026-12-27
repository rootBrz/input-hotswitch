#pragma once

namespace game {

// False before the main menu exists: call again later.
bool ShowMessage(const char* text);

// The box shown when a gamepad is plugged in: it says to turn the option off to go back to keyboard.
bool RemovePadConnectedMessage(); // false if another plugin changed it: it stays

// The game crashes on a tile without a name when the device changes.
void FixNamelessTiles();

class InterfaceManager {
public:
    static InterfaceManager* GetSingleton(); // null before the main menu

    // What the Xbox 360 Controller option calls. Updates every open menu.
    void SetPadDisabled(bool disabled);
};

// The settings menu reads the Xbox 360 Controller option only when it opens.
void RefreshPadOption(bool pad);

void RefreshActivatePrompt(); // the HUD only does it when the crosshair target changes

bool PadConnected();
bool PadDisabled(); // bDisable360Controller

} // namespace game
