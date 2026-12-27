#include "game/touched.hpp"

#undef NDEBUG
#include <cassert>
#include <cstdio>

using namespace game;

int main() {
    XINPUT_GAMEPAD pad{};
    assert(!PadTouched(pad));
    pad.sThumbLX = 10922; // drifting sticks
    pad.sThumbRY = -10922;
    pad.bLeftTrigger = 30;
    assert(!PadTouched(pad));
    pad.sThumbLX = -32768; // its absolute value does not fit the stick's 16 bits
    assert(PadTouched(pad));
    pad = {};
    pad.sThumbRY = -10923;
    assert(PadTouched(pad));
    pad = {};
    pad.bRightTrigger = 31;
    assert(PadTouched(pad));
    pad = {};
    pad.wButtons = XINPUT_GAMEPAD_A;
    assert(PadTouched(pad));

    uint8_t keys[256]{};
    keys[17] = 0x01; // not the "down" bit
    assert(!KeyboardTouched(keys));
    keys[255] = 0x80;
    assert(KeyboardTouched(keys));

    static_assert(sizeof(MouseState) == 20);
    MouseState mouse{};
    mouse.x = -1;
    mouse.y = 1;
    assert(!MouseTouched(mouse));
    mouse.x = -2;
    assert(MouseTouched(mouse));
    mouse = {};
    mouse.wheel = -120;
    assert(MouseTouched(mouse));
    mouse = {};
    mouse.buttons[7] = 0x80;
    assert(MouseTouched(mouse));
    puts("touched: ok");
}
