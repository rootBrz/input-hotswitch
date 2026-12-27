// Layout from the constructor (0x00A22660) and the poll (0x00A23010).
#pragma once

#include "game/addresses.hpp"
#include "game/memory.hpp"
#include "game/touched.hpp"

#include <cstddef>
#include <cstdint>

namespace game {

struct OSInputGlobals {
    struct Joystick { // DIJOYSTATE
        uint8_t state[80];
        uint8_t previousState[80];
    };

    bool padDisabled;
    uint32_t flags;
    void* directInput;
    void* joystickDevices[8];
    void* keyboardDevice;
    void* mouseDevice;
    Joystick joysticks[8];
    uint8_t unk0534[0x13C0];
    int32_t joystickCount;
    uint8_t keys[256];
    uint8_t previousKeys[256];
    uint32_t mouseCaps[11]; // DIDEVCAPS
    MouseState mouse;
    MouseState previousMouse;
    int32_t swapMouseButtons;
    uint8_t mouseSensitivity;
    uint32_t doubleClickTime;
    uint8_t mouseClicks[8];
    uint8_t unk1B60[32];
    void* rumble;
    void* rumbleEvent;
    bool rumbleOn;
    uint32_t unk1B8C;
    uint8_t unk1B90[4];
    uint8_t controls[4][28]; // by device, then action

    void StopRumble() { ThisCall(addr::kStopRumble, this); }
};
static_assert(offsetof(OSInputGlobals, keyboardDevice) == 0x2C);
static_assert(offsetof(OSInputGlobals, joystickCount) == 0x18F4);
static_assert(offsetof(OSInputGlobals, mouse) == 0x1B24);
static_assert(offsetof(OSInputGlobals, swapMouseButtons) == 0x1B4C);
static_assert(offsetof(OSInputGlobals, rumbleOn) == 0x1B88);
static_assert(offsetof(OSInputGlobals, controls) == 0x1B94);
static_assert(sizeof(OSInputGlobals) == 0x1C04);

} // namespace game
