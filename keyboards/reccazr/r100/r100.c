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

#include "keyboard_common.h"
#include "r100.h"

// Matrix positions that have a key (bit = column, see keyboard.json); the
// rest are ignored (MATRIX_MASKED in config.h)
const matrix_row_t matrix_mask[MATRIX_ROWS] = {
    0b0111111111111111,
    0b0011111111111111,
    0b0011111111111111,
    0b0010111111111111,
    0b1110111111111101,
    0b1111011111110111,
    0b1111111111111111,
};

static bool process_record_kb_inner(uint16_t keycode, keyrecord_t *record);
static void fn_hold_task(void);
_Static_assert(R100_STATUS_TOG == QMK_RGB_TOGGLE + 1, "R100_STATUS_TOG must follow the rdmctmzt_common keycodes (VIA custom keycode #16)");

// Battery level display: number row 1 .. = (12 LEDs)
const uint8_t Led_Batt_Index_Tab[BATTERY_LED_COUNT] = {20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31};

// ============================================================================
// LED matrix configuration
// ============================================================================
// Generated from the vendor VIA JSON (via_json/RECCAZR_R100_vendor.json).
// Chain order verified on hardware: physical rows top to
// bottom, each row left to right, 100 LEDs. The two status LEDs (Caps Lock,
// wireless/power) are NOT in the WS2812 chain.
// clang-format off
led_config_t g_led_config = { {
    {      0,      1,      2,      3,      4,      5,      6,      7,      8,      9,     10,     11,     12,     13,     14, NO_LED },
    {     19,     20,     21,     22,     23,     24,     25,     26,     27,     28,     29,     30,     31,     32, NO_LED, NO_LED },
    {     37,     38,     39,     40,     41,     42,     43,     44,     45,     46,     47,     48,     49,     50, NO_LED, NO_LED },
    {     55,     56,     57,     58,     59,     60,     61,     62,     63,     64,     65,     66, NO_LED,     67, NO_LED, NO_LED },
    {     71, NO_LED,     72,     73,     74,     75,     76,     77,     78,     79,     80,     81, NO_LED,     82,     83,     84 },
    {     88,     89,     90, NO_LED,     15,     91,     16,     17,     18,     92,     93, NO_LED,     94,     95,     96,     97 },
    {     33,     34,     35,     36,     51,     52,     53,     68,     69,     70,     54,     85,     86,     98,     99,     87 }
}, {
    {  0,  0}, { 12,  0}, { 25,  0}, { 37,  0}, { 50,  0}, { 62,  0}, { 75,  0}, { 87,  0}, {100,  0}, {112,  0}, {124,  0}, {137,  0},
    {149,  0}, {162,  0}, {174,  0}, {187,  0}, {199,  0}, {212,  0}, {224,  0}, {  0, 13}, { 12, 13}, { 25, 13}, { 37, 13}, { 50, 13},
    { 62, 13}, { 75, 13}, { 87, 13}, {100, 13}, {112, 13}, {124, 13}, {137, 13}, {149, 13}, {168, 13}, {187, 13}, {199, 13}, {212, 13},
    {224, 13}, {  3, 26}, { 19, 26}, { 31, 26}, { 44, 26}, { 56, 26}, { 68, 26}, { 81, 26}, { 93, 26}, {106, 26}, {118, 26}, {131, 26},
    {143, 26}, {156, 26}, {171, 26}, {187, 26}, {199, 26}, {212, 26}, {224, 32}, {  5, 38}, { 22, 38}, { 34, 38}, { 47, 38}, { 59, 38},
    { 72, 38}, { 84, 38}, { 96, 38}, {109, 38}, {121, 38}, {134, 38}, {146, 38}, {166, 38}, {187, 38}, {199, 38}, {212, 38}, {  8, 51},
    { 28, 51}, { 40, 51}, { 53, 51}, { 65, 51}, { 78, 51}, { 90, 51}, {103, 51}, {115, 51}, {128, 51}, {140, 51}, {157, 51}, {174, 51},
    {187, 51}, {199, 51}, {212, 51}, {224, 58}, {  2, 64}, { 17, 64}, { 33, 64}, { 79, 64}, {124, 64}, {137, 64}, {149, 64}, {162, 64},
    {174, 64}, {187, 64}, {199, 64}, {212, 64}
}, {
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 1, 4, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 1, 4, 4, 4, 4, 4, 1, 1, 1, 4, 1, 1, 1, 4, 4, 4, 4, 4
} };
// clang-format on

// ============================================================================
// QMK callbacks - delegate to lib/rdmctmzt_common
// ============================================================================

bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max) {
    if (!rgb_matrix_indicators_advanced_user(led_min, led_max)) {
        return false;
    }
    return kb_rgb_matrix_indicators_common(led_min, led_max);
}

void notify_usb_device_state_change_kb(struct usb_device_state usb_device_state) {
    kb_notify_usb_device_state_change(usb_device_state);
    notify_usb_device_state_change_user(usb_device_state);
}

bool led_update_kb(led_t led_state) {
    if (!led_update_user(led_state)) {
        return false;
    }
    return kb_led_update(led_state);
}

// ============================================================================
// Dedicated status LEDs (GPIO driven, not part of the WS2812 chain)
//   A0  Caps Lock : follows the host Caps Lock state
//   A10 Battery   : solid while charging, off when full or on battery,
//                   slow blink when the battery is low (unplugged),
//                   fast blink while pairing / reconnecting wirelessly
// ============================================================================
// Status LEDs on/off, stored in the 1-byte keyboard EEPROM block (bit 0).
// Default: off (the LEDs sit in an awkward spot on this board).
static uint8_t status_leds_cfg = 0;
#define STATUS_LEDS_ENABLED (status_leds_cfg & 0x01)

static void status_led_write(pin_t pin, bool on, bool on_state) {
    gpio_write_pin(pin, on ? on_state : !on_state);
}

static void status_leds_init(void) {
    status_led_write(R100_CAPS_LED_PIN, false, R100_CAPS_LED_ON_STATE);
    gpio_set_pin_output(R100_CAPS_LED_PIN);
    status_led_write(R100_CAPS_LED_PIN, false, R100_CAPS_LED_ON_STATE);
    status_led_write(R100_BATT_LED_PIN, false, R100_BATT_LED_ON_STATE);
    gpio_set_pin_output(R100_BATT_LED_PIN);
    status_led_write(R100_BATT_LED_PIN, false, R100_BATT_LED_ON_STATE);
}

// Fn+L feedback, since otherwise the LEDs only show something while Caps
// Lock is on, charging, low battery or pairing:
//   switched on  -> both LEDs solid for 1 s
//   switched off -> both LEDs blink twice quickly (150 ms on / 150 ms off)
static bool     status_confirm       = false;
static uint16_t status_confirm_timer = 0;

static void status_leds_task(void) {
    if (status_confirm && !Keyboard_Status.System_Sleep_Mode) {
        uint16_t t = timer_elapsed(status_confirm_timer);
        if (STATUS_LEDS_ENABLED ? (t < 1000) : (t < 600)) {
            bool on = STATUS_LEDS_ENABLED ? true : ((t / 150) % 2 == 0);
            status_led_write(R100_CAPS_LED_PIN, on, R100_CAPS_LED_ON_STATE);
            status_led_write(R100_BATT_LED_PIN, on, R100_BATT_LED_ON_STATE);
            return;
        }
        status_confirm = false;
    }
    if (Keyboard_Status.System_Sleep_Mode || !STATUS_LEDS_ENABLED) {
        status_led_write(R100_CAPS_LED_PIN, false, R100_CAPS_LED_ON_STATE);
        status_led_write(R100_BATT_LED_PIN, false, R100_BATT_LED_ON_STATE);
        return;
    }

    status_led_write(R100_CAPS_LED_PIN, kb_get_caps_lock_state(), R100_CAPS_LED_ON_STATE);

    bool     batt_on = false;
    uint16_t t       = timer_read();
    if (Led_Rf_Pair_Flg && Keyboard_Info.Key_Mode != QMK_USB_MODE) {
        batt_on = (t % 400) < 200; // fast blink: pairing / reconnecting
    } else if (es_stdby_pin_state == 1) {
        batt_on = true; // charging
    } else if (es_stdby_pin_state == 0 && (User_Power_Low || Keyboard_Info.Batt_Number <= BATTERY_LOW_THRESHOLD)) {
        batt_on = (t % 2000) < 250; // slow blink: low battery
    }
    status_led_write(R100_BATT_LED_PIN, batt_on, R100_BATT_LED_ON_STATE);
}

// Called by lib/rdmctmzt_common right before the MCU goes to sleep
void rdmctmzt_sleep_kb(void) {
    status_led_write(R100_CAPS_LED_PIN, false, R100_CAPS_LED_ON_STATE);
    status_led_write(R100_BATT_LED_PIN, false, R100_BATT_LED_ON_STATE);
}

void housekeeping_task_kb(void) {
    kb_housekeeping_task();
    fn_hold_task();
    status_leds_task();
    housekeeping_task_user();
}

void eeconfig_init_kb(void) {
    status_leds_cfg = 0;
    eeconfig_update_kb_datablock(&status_leds_cfg, 0, sizeof(status_leds_cfg));
    eeconfig_init_user();
}

void board_init(void) {
    kb_board_init();
    status_leds_init();
}

void keyboard_post_init_kb(void) {
    eeconfig_read_kb_datablock(&status_leds_cfg, 0, sizeof(status_leds_cfg));
    kb_keyboard_post_init();
    keyboard_post_init_user();
}

// ============================================================================
// Fixed Fn functions (hold 2 s)
// System functions are bound to PHYSICAL key positions on the Fn layers, so
// they survive any VIA remapping:
//   - a normal press does whatever VIA has assigned to that key;
//   - holding Fn+key for 2 s always triggers the built-in function.
// If VIA still has the built-in function on that key (the default), it works
// immediately as usual and the 2 s hold adds nothing.
// Functions that already use a hold (pairing, settings reset) count their own
// hold from the moment the function triggers.
// ============================================================================
#define FN_FIXED_HOLD_MS 2000
// Physical Fn key (right of the right Alt)
#define FN_KEY_ROW 5
#define FN_KEY_COL 10

typedef struct {
    uint8_t  row;
    uint8_t  col;
    uint16_t keycode;
} fn_fixed_t;

static const fn_fixed_t fn_fixed[] = {
    {2, 1, MD_BLE1},         // Fn+Q  BT channel 1 (switch on BT; keep holding 3 s more: pair)
    {2, 2, MD_BLE2},         // Fn+W  Bluetooth 2
    {2, 3, MD_BLE3},         // Fn+E  Bluetooth 3
    {2, 4, MD_24G},          // Fn+R  2.4 GHz pairing (switch on 2.4G; keep holding 3 s more)
    {4, 6, QK_BAT},          // Fn+B  battery level (while held)
    {4, 7, SIX_N},           // Fn+N  6KRO / NKRO
    {5, 0, MW_CH},           // Fn+LCtrl  Mac / Windows
    {5, 1, QK_WLO},          // Fn+LGui   Win lock
    {3, 9, R100_STATUS_TOG}, // Fn+L  status LEDs on/off
    {1, 13, EE_CLR},         // Fn+Backspace  settings reset (keep holding 3 s more)
};

static struct {
    bool        pending; // a fixed-function key is held, timer running
    bool        fired;   // the built-in function has been triggered
    uint16_t    keycode; // built-in function
    uint16_t    timer;
    keyrecord_t record;  // copy of the press, replayed for the function
} fn_hold;

static uint16_t fn_fixed_lookup(uint8_t row, uint8_t col) {
    for (uint8_t i = 0; i < ARRAY_SIZE(fn_fixed); i++) {
        if (fn_fixed[i].row == row && fn_fixed[i].col == col) {
            return fn_fixed[i].keycode;
        }
    }
    return KC_NO;
}

static void fn_hold_track(uint16_t via_keycode, keyrecord_t *record) {
    uint8_t row = record->event.key.row;
    uint8_t col = record->event.key.col;
    if (row >= MATRIX_ROWS || col >= MATRIX_COLS) {
        return; // encoder / combo events
    }
    if (record->event.pressed) {
        // Fn is "held" when the physical Fn key (matrix 5,10) is down, whatever
        // VIA assigned to it, or when a Fn layer (2/3) is active
        if (!(matrix_is_on(FN_KEY_ROW, FN_KEY_COL) || layer_state_is(2) || layer_state_is(3))) {
            return;
        }
        if (row == FN_KEY_ROW && col == FN_KEY_COL) {
            return;
        }
        uint16_t kc = fn_fixed_lookup(row, col);
        if (kc == KC_NO || kc == via_keycode) {
            return; // not a fixed position, or VIA kept the built-in function
        }
        if (fn_hold.pending && fn_hold.fired) {
            return; // one at a time
        }
        fn_hold.pending = true;
        fn_hold.fired   = false;
        fn_hold.keycode = kc;
        fn_hold.timer   = timer_read();
        fn_hold.record  = *record;
        return;
    }
    if (fn_hold.pending && fn_hold.record.event.key.row == row && fn_hold.record.event.key.col == col) {
        if (fn_hold.fired) {
            keyrecord_t rel     = fn_hold.record;
            rel.event.pressed   = false;
            rel.event.time      = timer_read();
            process_record_kb_inner(fn_hold.keycode, &rel);
        }
        fn_hold.pending = false;
        fn_hold.fired   = false;
    }
}

static void fn_hold_task(void) {
    if (fn_hold.pending && !fn_hold.fired && timer_elapsed(fn_hold.timer) >= FN_FIXED_HOLD_MS) {
        fn_hold.fired                = true;
        keyrecord_t press            = fn_hold.record;
        press.event.pressed          = true;
        press.event.time             = timer_read();
        process_record_kb_inner(fn_hold.keycode, &press);
    }
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    fn_hold_track(keycode, record);
    return process_record_kb_inner(keycode, record);
}

static bool process_record_kb_inner(uint16_t keycode, keyrecord_t *record) {
    if (keycode == R100_STATUS_TOG) {
        if (record->event.pressed) {
            status_leds_cfg ^= 0x01;
            eeconfig_update_kb_datablock(&status_leds_cfg, 0, sizeof(status_leds_cfg));
            status_confirm       = true;
            status_confirm_timer = timer_read();
        }
        return false;
    }
    if (!process_record_user(keycode, record)) {
        return false;
    }
    return kb_process_record_common(keycode, record);
}
