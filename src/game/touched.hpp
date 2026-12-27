#pragma once

#include <windows.h>
#include <xinput.h>

#include <cstdint>
#include <cstdlib>

namespace game {

// DIMOUSESTATE2
struct MouseState {
    int32_t x, y, wheel;
    uint8_t buttons[8];
};

// A pad rumbling on the desk can move the mouse this much per poll.
constexpr int kMouseNoise = 2;

// A third of the range: worn sticks drift past XInput's standard deadzones.
constexpr int kStickThreshold = 32767 / 3;

inline bool StickMoved(int x, int y) {
    return abs(x) > kStickThreshold || abs(y) > kStickThreshold;
}

inline bool PadTouched(const XINPUT_GAMEPAD& pad) {
    return pad.wButtons != 0 || pad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD ||
           pad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD ||
           StickMoved(pad.sThumbLX, pad.sThumbLY) ||
           StickMoved(pad.sThumbRX, pad.sThumbRY);
}

// 0x80: down
inline bool KeyboardTouched(const uint8_t (&keys)[256]) {
    for (uint8_t key : keys)
        if (key & 0x80)
            return true;
    return false;
}

inline bool MouseTouched(const MouseState& mouse) {
    for (uint8_t button : mouse.buttons)
        if (button & 0x80)
            return true;
    return mouse.wheel != 0 || abs(mouse.x) + abs(mouse.y) > kMouseNoise;
}

} // namespace game
