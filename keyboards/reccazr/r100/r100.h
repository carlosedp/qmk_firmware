/* Copyright 2026 rafale77
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include "rdmctmzt_common.h"

/* Toggle the two GPIO status LEDs (Caps Lock A0, battery A10) on/off.
 * Saved in EEPROM; VIA custom keycode #16. */
#define R100_STATUS_TOG (QMK_RGB_TOGGLE + 1)
#define ST_TOG R100_STATUS_TOG
