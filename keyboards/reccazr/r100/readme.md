# Reccazr R100

A compact-96% layout walnut mechanical keyboard with North facing per-key RGB, three connection modes (USB cable, Bluetooth and a 2.4 GHz dongle) and a built-in 400mAH battery, running custom QMK firmware.

![Reccazr R100](https://i.imgur.com/xnUJyQF.jpeg)

* Keyboard Maintainer: [Rafale77](https://github.com/rafale77)
* Hardware Supported: Reccazr R100

## Quick start

| What you want | What to do |
|---|---|
| Use it wired | Plug in the USB cable. It switches to USB on its own, whatever the switch position |
| Use Bluetooth | Unplug the cable and slide the switch to **BT** |
| Use the 2.4 GHz dongle | Unplug the cable and slide the switch to **2.4G** |
| Pick Bluetooth device 1, 2 or 3 | Switch on BT, press **Fn + Q**, **W** or **E** |
| Pair a new Bluetooth device | Switch on BT, hold **Fn + Q**, **W** or **E** for 3 seconds |
| Pair the 2.4 GHz dongle | Switch on 2.4G, hold **Fn + R** for 3 seconds |
| Check the battery | Hold **Fn + B** |
| Turn the lighting on or off | **Fn + Enter** |
| Turn the two status LEDs on or off | **Fn + L** |
| Wake the keyboard | Press any key |

## Connection modes

### The slide switch

| Switch position | Without a cable | With a cable connected to a computer |
|---|---|---|
| **USB** | Radio off (nothing is sent) | USB |
| **2.4G** | 2.4 GHz dongle | USB |
| **BT** | Bluetooth | USB |

### USB always comes first

* When the cable is connected to a computer, the keyboard always types over USB. The switch and the wireless keys do nothing while the computer has it, even while that computer is asleep.
* A switch change made while USB is connected takes effect when you unplug the cable.
* Plugging into a **charger** (or a USB port that does not talk to the keyboard) is not a USB connection. After about 5 seconds the keyboard goes back to the wireless mode chosen by the switch and keeps charging.
* The radio is turned off while the keyboard is on USB, to save battery. It comes back on its own when you unplug. Allow a second or two for the Bluetooth link to return.

### Bluetooth

* Three devices can be paired, one per channel. They appear as **R100-1**, **R100-2** and **R100-3**.
* **Fn + Q / W / E** selects channel 1 / 2 / 3. Holding the key for 3 seconds puts that channel into pairing mode. Then pick the keyboard in your computer's Bluetooth settings.
* These keys only work with the switch on BT and no USB connection.

### 2.4 GHz dongle

* With the switch on 2.4G, hold **Fn + R** for 3 seconds, then plug in the dongle (or keep it plugged in) to pair.
* This key only works with the switch on 2.4G and no USB connection.

## Special keys

### Base layer

* The top-right keys are **Home, Page Up, Page Down, End, Print Screen, Pause**.
* The key in the Num Lock position sends **Delete**. **Fn** + that key toggles Num Lock.
* **Fn + Left Ctrl** switches between the Windows and macOS layouts; the choice is remembered. On macOS, Alt and Command are swapped to match a Mac keyboard, and the F-row sends media keys (see below).

### Fn combinations

The **Fn** key is the one to the right of the right Alt.

| Fn + | Function |
|---|---|
| **Q / W / E** | Bluetooth channel 1 / 2 / 3 (hold 3 s to pair) |
| **R** | Hold 3 s to pair the 2.4 GHz dongle |
| **Left Ctrl** | Toggle Windows / macOS mode |
| **Left Win** | Windows key lock (Windows mode only) |
| **B** | Battery level, while held |
| **N** | Toggle 6-key / all-key rollover (NKRO; all-key is the default) |
| **L** | Status LEDs on/off |
| **Home** | Insert |
| **Num Lock position key** | Num Lock |
| **Backspace** (hold) | Reset all settings to default |
| **Enter** | Lighting on/off |
| **\\** | Next lighting effect |
| **; / '** | Colour (hue) down / up |
| **[ / ]** | Colour saturation down / up |
| **Up / Down** | Brightness up / down |
| **Left / Right** | Effect speed down / up |

### F-row

| Key | Windows: Fn + key | macOS: key alone | macOS: Fn + key |
|---|---|---|---|
| F1 | My Computer | Screen brightness down | F1 |
| F2 | Browser home | Screen brightness up | F2 |
| F3 | Calculator | Mission Control | F3 |
| F4 | Mail | Launchpad | F4 |
| F5 | Media player | F5 | F5 |
| F6 | Stop | F6 | F6 |
| F7 | Previous track | Previous track | F7 |
| F8 | Play / pause | Play / pause | F8 |
| F9 | Next track | Next track | F9 |
| F10 | Mute | Mute | F10 |
| F11 | Volume down | Volume down | F11 |
| F12 | Volume up | Volume up | F12 |

### Built-in functions that survive VIA changes

If you reassign keys in VIA, the system functions are still available: **hold Fn + the key for 2 seconds** and the built-in function runs, whatever VIA has assigned to that key. With the default layout they work straight away, without the 2-second hold.

| Fn + (hold 2 s) | Function |
|---|---|
| Q / W / E | Bluetooth channel 1 / 2 / 3 (keep holding 3 s more to pair) |
| R | 2.4 GHz pairing (keep holding 3 s more) |
| B | Battery level |
| N | 6-key / all-key rollover |
| Left Ctrl | Windows / macOS mode |
| Left Win | Windows key lock |
| L | Status LEDs on/off |
| Backspace | Settings reset (keep holding 3 s more) |

This works with the physical **Fn** key even if you reassign the Fn key itself in VIA.

## LED codes

### Key lights

| What you see | Meaning |
|---|---|
| Caps Lock key white | Caps Lock is on |
| Left Win key white | Windows key lock is on |
| **T** white while Fn is held | USB mode |
| **Q**, **W** or **E** blue while Fn is held | Bluetooth, channel 1, 2 or 3 |
| **R** green while Fn is held | 2.4 GHz |
| Channel key (Q/W/E blue, R green) blinking fast | Pairing mode, waiting for a device |
| Channel key blinking slowly | Reconnecting to a paired device |
| Channel key solid for about 2 seconds, then normal | Connected |
| Mode key (T, Q/W/E or R) lit for about a second | The connection mode just changed |
| All keys blink white 3 times | All-key rollover (NKRO) turned on, or brightness or speed already at its limit |
| Caps Lock key blinks yellow 3 times | All-key rollover turned off (6-key), or macOS mode selected |
| Caps Lock key blinks yellow once | Windows mode selected |
| Backspace blinking red, then solid red | Settings reset in progress (keep holding until it restarts) |
| All lights off, **1** key blinking red | Battery almost empty: charge now |

### Battery level (Fn + B)

The number row from **1** to **=** (12 keys) acts as a gauge. Each lit key is about 8 %.

| What you see | Meaning |
|---|---|
| Green keys | More than 50 % (the number of lit keys shows the level) |
| Yellow keys | 21 to 50 % |
| Red keys | 20 % or less |
| Green wave moving along the row | Charging |
| All 12 keys solid green | Fully charged |

### Status LEDs

The keyboard has two small status LEDs, **off by default** because of where they sit. **Fn + L** turns them on or off, and the choice is remembered. To confirm, both light for one second when you turn them on, and blink twice quickly when you turn them off. After that they only light for the events below.

| LED | What it shows |
|---|---|
| Caps Lock LED | On while Caps Lock is on |
| Battery LED (blue) | Solid while charging, off when full or on battery, slow blink when the battery is low (20 % or less), fast blink while pairing or reconnecting |

The battery LED may also show red or green from the charging circuit itself. Both LEDs turn off when the keyboard sleeps.

## Lighting

* Default effect: **Solid Reactive Multiwide** on a cyan background: each key press sends a wide ripple across the board.
* The lighting turns off after **10 minutes** without key presses on a cable, and after **3 minutes** on battery. The next key press turns it back on.
* On battery the lighting is limited to about 60 % of full brightness. Plugging in the cable restores full brightness straight away.
* Change the effect, colour, brightness and speed with the Fn keys above or in VIA.

## Battery and sleep

* Charge with any USB cable or charger. The keyboard keeps working while charging.
* On battery, in 2.4G or BT mode, the keyboard goes to **sleep after 5 minutes** without key presses: all lights go out and the radio sleeps. **Press any key to wake it**. It reconnects within a second or two, and the key that woke it may not be typed.
* With the switch on USB and no cable, the radio is off and the lighting turns off after 3 minutes.

## VIA

To remap keys, use VIA with the definition file `via_json/r100_qmk.json` (in VIA: Settings → Show Design tab → Design → Load). Use this file, not the one from the manufacturer: the custom keys and lighting effects differ.

The keyboard-specific keys appear under **Custom**:

| VIA key | Function |
|---|---|
| 2.4G Pair | 2.4 GHz pairing (hold 3 s, switch on 2.4G) |
| BT1 / BT2 / BT3 | Bluetooth channel (hold 3 s to pair, switch on BT) |
| BAT | Battery level while held |
| WLO | Windows key lock |
| SIX_N | 6-key / all-key rollover |
| TEST | LED colour test (Space cycles red, green, blue, white; most other keys exit) |
| MW_CH | Windows / macOS mode |
| RTOG | Lighting on/off |
| Status LED | Status LEDs on/off |

Entries shown as **-** are unused.

## Resetting

Hold **Fn + Backspace**. The Backspace key blinks red for about 3 seconds, then stays red, and the keyboard restarts with the default settings: default keymap (VIA changes are erased), default lighting, status LEDs off. Bluetooth and dongle pairings are kept.

## Updating the firmware

1. Put the keyboard in its bootloader by holding **Esc** while plugging in the cable (bootmagic), or use `QK_BOOT`. A drive named **NO NAME** appears on your computer.
2. Copy the firmware file (`reccazr_r100_default.bin`) onto it. The drive disappears by itself and the keyboard restarts.

On macOS, copy from the Terminal with `cp -X reccazr_r100_default.bin /Volumes/NO\ NAME/` so that Finder does not add hidden files to the drive.
