/* Copyright 2026 rafale77
 * Based on the Epomaker Galaxy100 Lite port by Carlos Eduardo de Paula
 * (carlosedp/qmk_firmware) and lib/rdmctmzt_common.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

/* Ignore the 12 matrix positions that have no key: electrical noise there
 * restarted the idle timer while on the cable (no RGB timeout, no key typed). */
#define MATRIX_MASKED

/* Mechanical locking support. Use KC_LCAP, KC_LNUM or KC_LSCR instead in keymap */
#define LOCKING_SUPPORT_ENABLE
#define LOCKING_RESYNC_ENABLE

#define MATRIX_UNSELECT_DRIVE_HIGH
#define CORTEX_ENABLE_WFI_IDLE FALSE

/* Ensure we jump to bootloader if the RESET keycode was pressed */
#define EARLY_INIT_PERFORM_BOOTLOADER_JUMP TRUE

#ifndef NOP_FUDGE
#    define NOP_FUDGE 0.4
#endif

/* EEPROM: shared FS026 budget (2048 bytes, see lib/rdmctmzt_common/fs026_eeprom.h).
 * The 7x16 matrix costs 224 bytes per VIA layer, so 6 layers like the
 * Galaxy100 Lite (same matrix) to keep ~570 bytes of macro space. */
#define DYNAMIC_KEYMAP_LAYER_COUNT 6
#include "fs026_eeprom.h"
#define FEE_PAGE_SIZE (0x200)
#define FEE_PAGE_COUNT (8)
#define FEE_PAGE_BASE_ADDRESS (0x1F000)
#define FEE_MCU_FLASH_SIZE (0x1000)
#define EECONFIG_USER_DATA_SIZE 4
#define EECONFIG_KB_DATA_SIZE 1
#define TRANSIENT_EEPROM_SIZE 4096

/* ---------------------------------------------------------------------------
 * RGB matrix: 100 per-key WS2812 LEDs, chain row by row, left to right
 * (verified on hardware).
 * ------------------------------------------------------------------------- */
#define RGB_MATRIX_LED_COUNT 100

#define RGB_MATRIX_KEYPRESSES
#define RGB_MATRIX_KEYRELEASES
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
/* Turn the RGB off after 10 minutes without key presses (3 minutes on battery) */
#define RGB_MATRIX_TIMEOUT 600000
/* Same cap as the vendor VIA file (0..160). Raise with care: 100 LEDs on
 * a battery board. */
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 160
#define RGB_MATRIX_SLEEP
/* Defaults (applied when the settings are reset, e.g. Fn+Backspace hold):
 * Solid Reactive Multiwide, cyan background (#00FFFF). */
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
#define RGB_MATRIX_DEFAULT_HUE 128 // cyan: 180 deg
#define RGB_MATRIX_DEFAULT_SAT 255

/* BLE configuration. Any ID that differs from what the radio module reports
 * makes the firmware push these names to the module once. */
#define USER_BLE_ID (0x3019)
#define USER_BLE1_NAME "R100-1"
#define USER_BLE2_NAME "R100-2"
#define USER_BLE3_NAME "R100-3"

/* Dedicated status LEDs on plain GPIOs (active low: pin low lights them).
 * ON_STATE: 1 = pin high lights the LED, 0 = pin low lights it. */
#define R100_CAPS_LED_PIN A0
#define R100_CAPS_LED_ON_STATE 0
#define R100_BATT_LED_PIN A10
#define R100_BATT_LED_ON_STATE 0

/* USB behaviour (see readme):
 * - USB priority: a working USB connection always wins; the slide switch is
 *   radio off (USB position) / 2.4G / BT and applies when USB is not in use
 * - no library low-power sleep in USB mode (QMK USB suspend handling instead) */
#define USB_PRIORITY_ENABLE 1
#define USB_AUTO_SWITCH_ENABLE 0
#define USB_MODE_SLEEP_ENABLE 0
/* Radio module asleep while in USB mode (the stock firmware kept it on) */
#define RADIO_SLEEP_IN_USB 1

/* Battery saver, active while no cable is plugged in (see readme):
 * - sleep after 5 minutes without key presses in 2.4G/BT mode (a key wakes it)
 * - RGB off after 3 minutes without key presses (10 minutes with a cable)
 * - no LED channel brighter than 96/255 (about 60 % of the 160 maximum) */
#define IDLE_SLEEP_TIMEOUT 300000
#define BATTERY_RGB_TIMEOUT 180000
#define BATTERY_RGB_MAX_VAL 96

/* LED indices used by lib/rdmctmzt_common/keyboard_common.c */
#define LED_CAP_INDEX 55   // Caps Lock key (also lit, on top of the A0 status LED)
#define LED_WIN_L_INDEX 89 // Left GUI key
#define LED_BATT_INDEX 20  // '1' key: low battery blink
#define LED_BLE_1_INDEX 38 // Q
#define LED_BLE_2_INDEX 39 // W
#define LED_BLE_3_INDEX 40 // E
#define LED_2P4G_INDEX 41  // R
#define LED_USB_INDEX 42   // T
// Required by the library but unused: LED_CONNECTION_INDICATOR_ENABLE stays 0
#define LED_CONNECTION_INDEX 0
