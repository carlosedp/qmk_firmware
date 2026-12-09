# Reccazr R100

Three-mode (USB / Bluetooth / 2.4 GHz) 1800-layout board made by RDMCTMZT
(PCB `R100 SMARGBQMKKC-RDR-SDW-20240827-V02`), Essemi ES32FS026 (Cortex-M0,
128 KB flash, 16 KB RAM), VID/PID `0x36B0:0x3019`.

The vendor publishes neither source nor firmware. This port reuses the
open `lib/rdmctmzt_common` library and the platform setup of the Epomaker
Galaxy100 Lite from [carlosedp/qmk_firmware](https://github.com/carlosedp/qmk_firmware)
(via [BunnyHorseCat/QMKRDRCommon](https://github.com/BunnyHorseCat/QMKRDRCommon)).
The Galaxy100 Lite is the closest relative: same MCU, same 7x16 matrix on the
same pins (rows `B0 B3 B4 B5 B6 B7 B1`, cols `D15 D14 C15 C14 C13 D3 D2 C12
C11 C10 A14 C9 C8 C7 C6 B15`), same WS2812 driver on `A2` (GP16C2T1 PWM + DMA),
same SPI radio module and mode switch pins (`B12` = 2.4G, `B13` = BT).

* Keyboard maintainer: rafale77
* Hardware supported: Reccazr R100 (RDMCTMZT ES32FS026 PCB)

## Build

    qmk compile -kb reccazr/r100 -km default

The `default` keymap has VIA enabled.

## Flash

1. Put the board in its bootloader by holding **Esc** while plugging in the
cable (bootmagic), or use `QK_BOOT`.
2. A ~105 KB FAT drive named `NO NAME` mounts.
3. Copy `reccazr_r100_default.bin` onto it. The drive ejects itself and the board
   restarts.

**Size limit: 80 KB.** The bootloader only writes the first 80 KB
(81,920 bytes) of the image. A larger image is cut short, and since the
initial values of RAM variables sit at its end, it does not boot (found with
an 81,960-byte build). `ld/FS026_80K.ld` (selected in `rules.mk`) makes the
link fail instead of producing such an image. Space was recovered from the
library: integer ADC calibration in `user_battery.c` (was float/double,
~1.5 KB of soft-float) and no newlib `printf` in `user_system.c`. Other FS026
boards using the same bootloader are subject to the same limit.

The bootloader is separate from the application (`bootloader_jump()` in
`lib/rdmctmzt_common/user_system.c` remaps flash to it), so a bad image
should not brick the board, as long as you can still enter the bootloader
**without** running the application. Check how your board enters it before
flashing (a key held while plugging in that the bootloader handles itself, or
a reset pad). There is no way to back up the stock firmware: the drive is
empty. Ask the vendor for the stock `.bin` before flashing if you might want
to go back.

## VIA

Load `via_json/r100_qmk.json` in VIA (Settings → Show Design tab → Design →
Load). Do **not** use the manufacturer's VIA file with this firmware (it is
not included here): its custom keycode order (`MW_CH` and `RGB_RTOG` at
#8/#9) and its effect list do not match this build. The
maintained file follows the `rdmctmzt_common` keycode order and the effect
order this firmware actually compiles. If you change
`rgb_matrix.animations` in `keyboard.json`, regenerate the effect dropdown.

## Default keymap

| Layer | Purpose |
|-------|---------|
| 0 | Windows base |
| 1 | macOS base (Alt/Gui swapped, media on F-row) |
| 2 | Windows Fn (`MO(2)`) |
| 3 | macOS Fn (`MO(3)`) |

Fn layer: `Fn+Q/W/E` Bluetooth channel 1/2/3 (switch on BT; hold ~3 s to
pair), `Fn+R` held ~3 s pairs the 2.4G dongle (switch on 2.4G),
`Fn+B` battery level on the number row, `Fn+N` 6KRO/NKRO, `Fn+LGui` Win lock,
`Fn+LCtrl` Mac/Win toggle, `Fn+L` status LEDs on/off, `Fn+Backspace` (hold) EEPROM reset, `Fn+Home`
Insert, `Fn+arrows` brightness/speed, `Fn+[ ] \ ; ' Enter`
saturation, effect, hue, RGB toggle.

### Fixed Fn functions (survive VIA remapping)

These system functions are tied to the physical key, not to what VIA
stores. A normal Fn+key press does whatever VIA assigns; **holding Fn+key
for 2 s** always triggers the built-in function. With the default keymap
the Fn layer already has them, so they also work immediately.

| Fn + | Function |
|------|----------|
| Q / W / E | Bluetooth channel 1 / 2 / 3, switch on BT (keep holding 3 s more to pair) |
| R | 2.4 GHz pairing, switch on 2.4G (keep holding 3 s more) |
| B | battery level (while held) |
| N | 6KRO / NKRO |
| LCtrl | Mac / Windows |
| LGui | Win lock |
| L | status LEDs on/off |
| Backspace | settings reset (keep holding 3 s more) |

"Fn held" means the physical Fn key (matrix 5,10) is down, whatever VIA
assigned to it, or a Fn layer (2/3) is active, so this also survives
remapping or moving the Fn key.

Top-right keys: `Home PgUp PgDn End PrtSc Pause`; `Fn+Home` = Insert.
The Num Lock key sends Delete; `Fn`+that key toggles Num Lock.

RGB defaults: Solid Reactive Multiwide with a cyan background (`#00FFFF`),
and the RGB turns off after 10 minutes
without key presses (3 minutes on battery, see below). Defaults apply after a settings reset (hold
`Fn+Backspace`).

## Library fixes

`lib/rdmctmzt_common` carries these changes made for this board:

* **USB restart after wireless.** Switching back to USB (mode switch,
  `MD_USB`, or plugging the cable in while wireless) used to re-initialise
  the USB registers directly, after `Usb_Disconnect()` had reset the
  peripheral behind the ChibiOS driver's back. The host then never saw the
  keyboard again, and since the battery keeps the MCU running, re-plugging
  did not help. `es_restart_usb_driver()` now only re-enables the USB clock
  and flags a restart; `es_usb_restart_task()` (from the housekeeping task)
  restarts the driver through ChibiOS (`restart_usb_driver()`).
* **USB SET_ADDRESS** (fixed upstream, no workaround in this port). The old
  ES32 USB driver busy-waited about 2 ms between arming the status stage of
  SET_ADDRESS in hardware and arming it again in software. When the host
  finished the status stage during that wait, a stale zero-length packet
  stayed armed on EP0 and GET_DESCRIPTOR at the new address could not be
  answered, so the keyboard randomly failed to enumerate. The official
  ChibiOS-Contrib now records the address and writes it after the status
  stage (QMK's ChibiOS-Contrib has the fix); this port carried its own fix
  (linker wraps) until then.
* **USB priority** (`USB_PRIORITY_ENABLE`, default 0, `es_usb_priority_task()`
  in `three_mode.c`, guards in `Handle_Mode_Switch_Change()` and
  `kb_process_record_common()`).
* **Radio sleep in USB mode** (`RADIO_SLEEP_IN_USB`, default 0,
  `es_radio_power_task()` in `three_mode.c`): uses the module's own sleep
  command and wake line.
* **USB-mode sleep switch.** `USB_MODE_SLEEP_ENABLE` (default 1). The R100
  sets it to 0: in USB mode the library no longer enters its own low-power
  sleep when USB traffic stops (that path reconfigures clocks and
  peripherals and halts the MCU); QMK's standard USB suspend handling is
  used instead.
* **Sleep hook.** `User_Sleep()` calls a weak `rdmctmzt_sleep_kb()` so the
  board can turn off its GPIO status LEDs before sleeping. The low-power idle
  hook calls it again right before the MCU stops: the board's LED task may
  have re-lit them in between, and GPIO outputs keep their state in sleep.
* **Charger detection.** A cable with power but no host traffic makes the USB
  core report SUSPEND even though the keyboard was never configured. USB
  priority counts SUSPEND only after a real configuration, so a power-only
  cable falls back to the radio after 5 s like a charger.

## Matrix noise

The 7x16 matrix has 12 positions without a key. Noise on one of them (seen
on the cable, nothing typed) restarted the idle timer, so the RGB timeout
never fired. `MATRIX_MASKED` (`config.h`) with `matrix_mask[]` (`r100.c`)
ignores those positions, and `DEBOUNCE_TYPE = sym_defer_pk` registers a
press only after 5 ms of stable contact (`asym_eager_defer_pk` took a single
noise sample as a press).

## USB behaviour

USB has priority (`USB_PRIORITY_ENABLE 1`, replaces the library's
auto-switch):

* While the host has the keyboard connected over USB (including while the
  host sleeps), the slide switch and the wireless mode keys (Fn+Q/W/E/R,
  pairing) are ignored. A switch change made meanwhile applies when the cable
  is unplugged.
* Plugging the cable in while on 2.4G or BT switches to USB (T flashes). If no
  host configures the keyboard within 5 s (a charger), it goes back to the
  switch's radio mode and keeps charging; it tries USB again on the next
  plug-in.
* Without a USB connection the slide switch decides: USB position = radio
  off, 2.4G, BT.
* Keys never change the connection mode (no `MD_USB`): `Fn+Q/W/E` only pick
  the Bluetooth channel / pair when the switch is on BT, `Fn+R` only pairs
  when it is on 2.4G, and none of them do anything while USB is connected to
  a host. In VIA the removed custom keycodes show as "-" (their slots are kept
  so the later keycodes keep their numbers).
* The radio module sleeps whenever the keyboard is in USB mode
  (`RADIO_SLEEP_IN_USB 1`; the stock firmware left it on) and is woken, with
  the wireless mode re-sent, when the keyboard goes back to 2.4G or BT. Allow a
  second or so for the Bluetooth link to come back.

## Battery saver

Active whenever no cable is plugged in (no VBUS for 0.5 s; a charger counts as
plugged in):

* **Sleep after 5 minutes** without key presses in 2.4G or BT mode
  (`IDLE_SLEEP_TIMEOUT 300000`). The keyboard asks the radio module to sleep
  the same way the module itself does, then the MCU enters its low-power
  mode; all LEDs go dark. Any key wakes it and the wireless link reconnects
  (the key that wakes it may not be sent). If the module refuses, it tries again
  30 s later. Not active with the switch in the USB position (radio off).
* **RGB off after 3 minutes** without key presses (`BATTERY_RGB_TIMEOUT
  180000`); with a cable `RGB_MATRIX_TIMEOUT` (10 minutes) applies.
* **Brightness cap** (`BATTERY_RGB_MAX_VAL 96`): no LED channel goes above
  96/255 (about 60 % of the normal 160 maximum). Brighter pixels are scaled
  down with their colour kept; dimmer settings are unchanged. Nothing is
  written to EEPROM: plugging the cable in restores full brightness.

All three live in `lib/rdmctmzt_common/three_mode.c` (`es_battery_saver_task()`)
and the LED driver, and default to off for other boards.

## Hardware notes (verified on the R100)

| Item | Detail |
|------|--------|
| Matrix | 7x16, same pins as every other RDMCTMZT ES32 board |
| RGB | 100 WS2812 key LEDs on `A2`, chain row by row, left to right |
| Status LEDs | Plain GPIOs: Caps Lock on `A0`, battery (blue) on `A10` |
| Mode switch | `B12` low = 2.4G, `B13` low = BT, both high = USB |
| Radio module | Same SPI module/protocol as the other boards: Bluetooth and 2.4G work |
| Battery | ADC on `C4`, charge status on `A13`; Fn+B shows the level |

### Status LEDs

The two status LEDs are on plain GPIOs (found by toggling every spare pin):

* `A0` Caps Lock: follows the host Caps Lock state (the Caps key backlight
  also lights white).
* `A10` battery (blue channel of an RGB LED; red/green are driven by the
  charging circuit, not the MCU): solid while charging, off when full or on battery, slow
  blink when the battery is low, fast blink while pairing/reconnecting.

Both are **off by default** (they sit in an awkward spot): `Fn+L`
(`ST_TOG`, VIA custom keycode #16) turns them on/off, saved in EEPROM.

Both LEDs are active low (`R100_*_LED_ON_STATE 0` in `config.h`). Both LEDs are switched off before
the board sleeps (`rdmctmzt_sleep_kb()` hook added to
`lib/rdmctmzt_common/user_system.c`).
