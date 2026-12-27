# Input Hotswitch

NVSE plugin for Fallout: New Vegas that lets you swap between gamepad and keyboard/mouse at any time. Pick up the
gamepad and the game uses it, touch the mouse or a key and you're back on keyboard. Menus and button prompts change too.

## Install

You need [xNVSE](https://github.com/xNVSE/NVSE) and game version 1.4.0.525. Install the archive with a mod manager or
unpack it into `Data`.

## Details

The game already has an Xbox 360 Controller option in its settings. The plugin flips it for you whenever you touch the
other device, and the settings menu shows the change right away.

- If you use both at once, the gamepad wins.
- Small stick movements are ignored (less than a third of the way), so stick drift won't switch you.
- Rumble stops when you go to keyboard and respects the Vibration setting.
- JIP LN's `GetController` returns 1 only while the gamepad is in use.
- The game's message when you plug in a gamepad is gone. The one when it disconnects still shows.
- If you switch with the key bindings page open, the game closes it.
- Steam Input layouts that send keys or mouse movement count as keyboard/mouse.

If you uninstall the mod and your gamepad stops working, turn the Xbox 360 Controller option back on.

## Stewie's Tweaks

Stewie's Tweaks can do something similar with `bToggleControllerIfAttackPressed`, but only left click and A switch.

The included `Tweaks/INIs/InputHotswitch.ini` turns that tweak off, along with
`bAllowKeyboardAndMouseWithControllerConnected`, since you don't need either with this mod.

## Something broke?

If another plugin breaks the hook, you'll get a message in the main menu, with the name of the DLL if it can be found.
There's also a log in `logs/InputHotswitch.log`.

## Building

Run `./build.sh`. You need clang, lld, MinGW (i686) and 7z. The scripts in `tests` need Wine.

## Credits

- [WallSoGB](https://github.com/WallSoGB) for SafeWrite, taken from
  [Fallout-Real-Time-Menus](https://github.com/WallSoGB/Fallout-Real-Time-Menus)
- lStewieAl, whose Tweaks showed how to fix a crash on menu elements without a name
- [xNVSE](https://github.com/xNVSE/NVSE) team

GPL-3.0
