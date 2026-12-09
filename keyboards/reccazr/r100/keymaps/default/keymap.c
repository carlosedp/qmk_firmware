/* Copyright 2026 rafale77
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include QMK_KEYBOARD_H

// Layer 0: Windows base      Layer 2: Windows Fn (MO(2))
// Layer 1: macOS base        Layer 3: macOS Fn   (MO(3))
// Fn + LCtrl toggles Windows / macOS (layout + mode, saved).
// Fn + Q/W/E = BT channel 1/2/3 (switch on BT), hold 3 s to pair;
// Fn + R held 3 s = pair 2.4G (switch on 2.4G). The mode follows the switch / USB host.
// Fn + B = battery, Fn + LGui = Win lock
// Fn + L = status LEDs (Caps / battery) on/off
// Num Lock key = Delete (Fn + it = Num Lock), Fn + Home = Insert
// Holding Fn + key 2 s always runs the built-in function (see readme)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_1800_ansi(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_HOME, KC_PGUP, KC_PGDN, KC_END,  KC_PSCR, KC_PAUS,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,          KC_DEL,  KC_PSLS, KC_PAST, KC_PMNS,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,          KC_P7,   KC_P8,   KC_P9,   KC_PPLS,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT,                    KC_P4,   KC_P5,   KC_P6,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,          KC_UP,   KC_P1,   KC_P2,   KC_P3,   KC_PENT,
        KC_LCTL, KC_LGUI, KC_LALT,                   KC_SPC,                    KC_RALT, MO(2),   KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT, KC_P0,   KC_PDOT
    ),
    [1] = LAYOUT_1800_ansi(
        KC_ESC,  KC_BRID, KC_BRIU, KC_MCTL, KC_LPAD, KC_F5,   KC_F6,   KC_MPRV, KC_MPLY, KC_MNXT, KC_MUTE, KC_VOLD, KC_VOLU, KC_HOME, KC_PGUP, KC_PGDN, KC_END,  KC_PSCR, KC_PAUS,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,          KC_DEL,  KC_PSLS, KC_PAST, KC_PMNS,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,          KC_P7,   KC_P8,   KC_P9,   KC_PPLS,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT,                    KC_P4,   KC_P5,   KC_P6,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,          KC_UP,   KC_P1,   KC_P2,   KC_P3,   KC_PENT,
        KC_LCTL, KC_LALT, KC_LGUI,                   KC_SPC,                    KC_RGUI, MO(3),   KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT, KC_P0,   KC_PDOT
    ),
    [2] = LAYOUT_1800_ansi(
        _______, KC_MYCM, KC_WHOM, KC_CALC, KC_MAIL, KC_MSEL, KC_MSTP, KC_MPRV, KC_MPLY, KC_MNXT, KC_MUTE, KC_VOLD, KC_VOLU, KC_INS,  _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, EE_CLR,           KC_NUM,  _______, _______, _______,
        _______, MD_BLE1, MD_BLE2, MD_BLE3, MD_24G,  _______,  _______, _______, _______, _______, _______, RM_SATD, RM_SATU, RM_NEXT,          _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, ST_TOG,  RM_HUED, RM_HUEU, RM_TOGG,                   _______, _______, _______,
        _______, _______, _______, _______, _______, QK_BAT,  SIX_N,   _______, _______, _______, _______, _______,          RM_VALU, _______, _______, _______, _______,
        MW_CH,   QK_WLO,  _______,                   _______,                   _______, _______, _______, RM_SPDD, RM_VALD, RM_SPDU, _______, _______
    ),
    [3] = LAYOUT_1800_ansi(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_INS,  _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, EE_CLR,           KC_NUM,  _______, _______, _______,
        _______, MD_BLE1, MD_BLE2, MD_BLE3, MD_24G,  _______,  _______, _______, _______, _______, _______, RM_SATD, RM_SATU, RM_NEXT,          _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, ST_TOG,  RM_HUED, RM_HUEU, RM_TOGG,                   _______, _______, _______,
        _______, _______, _______, _______, _______, QK_BAT,  SIX_N,   _______, _______, _______, _______, _______,          RM_VALU, _______, _______, _______, _______,
        MW_CH,   QK_WLO,  _______,                   _______,                   _______, _______, _______, RM_SPDD, RM_VALD, RM_SPDU, _______, _______
    )
};
// clang-format on
