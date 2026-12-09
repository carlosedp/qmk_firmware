/* Copyright 2024 Finalkey
 * Copyright 2024 LiWenLiu <https://github.com/LiuLiuQMK>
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
#include "rdmctmzt_common.h"
#include "keyboard_common.h" // Test_Led

uint16_t Usb_Suspend_Delay = 0;
uint16_t Usb_Change_Mode_Delay = 0;
bool Usb_Change_Mode_Wakeup = false;
bool Mode_Synchronization_Signal = false;

uint16_t g_usb_sof_frame_id = 0;
uint16_t g_usb_sof_frame_id_last = 0;
bool Usb_Dis_Connect = false;

void Mode_Synchronization(void) {
    switch(Keyboard_Info.Key_Mode) {
        case QMK_BLE_MODE: {
            switch (Keyboard_Info.Ble_Channel) {
                case QMK_BLE_CHANNEL_1: Spi_Send_Commad(USER_SWITCH_BLE_1_MODE);    break;
                case QMK_BLE_CHANNEL_2: Spi_Send_Commad(USER_SWITCH_BLE_2_MODE);    break;
                case QMK_BLE_CHANNEL_3: Spi_Send_Commad(USER_SWITCH_BLE_3_MODE);    break;
                default:                                                            break;
            }
            break;
        }
        case QMK_2P4G_MODE:             Spi_Send_Commad(USER_SWITCH_2P4G_MODE);     break;
        case QMK_USB_MODE:              Spi_Send_Commad(USER_SWITCH_USB_MODE);      break;
        default:                                                                    break;
    }
}

void Ble_Name_Synchronization(void) {
    switch(Ble_Name_Spi_Count) {
        case QMK_BLE_CHANNEL_1:         Spi_Send_Commad(USER_BLE1_WRITE_NAME);      Ble_Name_Spi_Count++;   break;
        case QMK_BLE_CHANNEL_2:         Spi_Send_Commad(USER_BLE2_WRITE_NAME);      Ble_Name_Spi_Count++;   break;
        case QMK_BLE_CHANNEL_3:         Spi_Send_Commad(USER_BLE3_WRITE_NAME);      Ble_Name_Spi_Count++;   break;
        default:                                                                                            break;
    }

    if(Ble_Name_Spi_Count >  QMK_BLE_CHANNEL_3) {
        Ble_Name_Spi_Count = QMK_BLE_CHANNEL_1;
        Ble_Name_Spi_Send = false;
    }
}

uint8_t es_keyboard_leds(void) {
    switch (Keyboard_Info.Key_Mode) {
        // In wireless modes the host LED report arrives through the RF module
        // (SPI status packet), not the USB driver.
        case QMK_2P4G_MODE: return Keyboard_Status.System_Led_Status;
        case QMK_BLE_MODE:  return Keyboard_Status.System_Led_Status;
        case QMK_USB_MODE:  break;
        default:            break;
    }

    if(es_qmk_driver) {
		return((*es_qmk_driver->keyboard_leds)());
	}

    return 0;
}

void es_send_keyboard(report_keyboard_t *report) {
    switch (Keyboard_Info.Key_Mode) {
        case QMK_2P4G_MODE: User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_keyboard_t));  break;
        case QMK_BLE_MODE:  User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_keyboard_t));  break;
        case QMK_USB_MODE:  break;
        default:            break;
    }

    if(es_qmk_driver) {
		(*es_qmk_driver->send_keyboard)(report);
	}
}

void es_send_nkro(report_nkro_t *report) {
    switch (Keyboard_Info.Key_Mode) {
        case QMK_2P4G_MODE: User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_nkro_t));  break;
        case QMK_BLE_MODE:  User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_nkro_t));  break;
        case QMK_USB_MODE:  break;
        default:            break;
    }

    if(es_qmk_driver) {
		(*es_qmk_driver->send_nkro)(report);
	}
}

void es_send_mouse(report_mouse_t *report) {
    switch (Keyboard_Info.Key_Mode) {
        case QMK_2P4G_MODE: User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_mouse_t));  break;
        case QMK_BLE_MODE:  User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_mouse_t));  break;
        case QMK_USB_MODE:  break;
        default:            break;
    }


    if(es_qmk_driver) {
		(*es_qmk_driver->send_mouse)(report);
	}
}

void es_send_extra(report_extra_t *report) {
    switch (Keyboard_Info.Key_Mode) {
        case QMK_2P4G_MODE: User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_extra_t));  break;
        case QMK_BLE_MODE:  User_bluetooth_send_keyboard((uint8_t *)report,sizeof(report_extra_t));  break;
        case QMK_USB_MODE:  break;
        default:            break;
    }

    if(es_qmk_driver) {
		(*es_qmk_driver->send_extra)(report);
	}
}

#ifdef RAW_ENABLE
void es_send_raw_hid(uint8_t *data, uint8_t length) {
    if(!es_qmk_driver) {
        return;
    }

    if(es_qmk_driver && es_qmk_driver->send_raw_hid) {
		(*es_qmk_driver->send_raw_hid)(data, length);
	}
}
#endif

volatile host_driver_t * es_qmk_driver = NULL;
const host_driver_t es_user_driver  = {
    .keyboard_leds = es_keyboard_leds,
    .send_keyboard = es_send_keyboard,
    .send_nkro = es_send_nkro,
    .send_mouse = es_send_mouse,
    .send_extra = es_send_extra,
#ifdef RAW_ENABLE
    .send_raw_hid = es_send_raw_hid,
#endif
};

void User_bluetooth_send_keyboard(uint8_t *report, uint32_t len) {
	if(app_2g4_buffer_full()) {
		return;
	}

    if (len > USER_KEYBOARD_LENGTH - 3) {
        len = USER_KEYBOARD_LENGTH - 3;
    }

    uint8_t Temp_Tx_Buf[USER_KEYBOARD_LENGTH] = {0};

    Temp_Tx_Buf[0] = USER_KEYBOARD_COMMAND;
    Temp_Tx_Buf[1] = USER_KEYBOARD_LENGTH;

    if (len == sizeof(report_keyboard_t)) {  //六键
        memcpy((void *)&Temp_Tx_Buf[3], report, len);
        Temp_Tx_Buf[2] = USER_KEY_BYTE_DATA;
    } else {
        switch (report[0]) {
            case KB_REPORT_ID: {            //全键
                memcpy((void *)&Temp_Tx_Buf[3], report, len);
                Temp_Tx_Buf[2] = USER_KEY_BIT_DATA;
                break;
            }
            case SYS_REPORT_ID: {           //系统键
                memcpy((void *)&Temp_Tx_Buf[3], report, len);
                Temp_Tx_Buf[2] = USER_SYSTEM_DATA;
                break;
            }
            case CON_REPORT_ID: {           //多媒体键
                memcpy((void *)&Temp_Tx_Buf[3], report, len);
                Temp_Tx_Buf[2] = USER_CONSUMER_DATA;
                break;
            }
            case MOUSE_REPORT_ID: {         //鼠标
                memcpy((void *)&Temp_Tx_Buf[3], report, len);
                Temp_Tx_Buf[2] = USER_MOUSE_DATA;
                break;
            }
            default: {
                break;
            }
        }
    }

    memcpy(app_2g4_data[app_2g4_data_rev], Temp_Tx_Buf, USER_KEYBOARD_LENGTH);
    app_2g4_buffer_rev_add();
}

void User_Usb_Init(void) {
    /*Using USB_SOF to calibrate the internal clock*/
    md_rcu_enable_csu(RCU);
    CSU->CON |= CSU_CON_AUTOEN_MSK;
    CSU->CON |= CSU_CON_CNTEN_MSK;
}

// Switching back to USB at runtime (mode switch, MD_USB key, cable plugged in
// while wireless). Usb_Disconnect() resets the USB peripheral and gates its
// clock behind the back of the ChibiOS USB driver, so re-initialising the
// registers here left the driver and the hardware out of step and the host
// never re-enumerated the keyboard (on battery the MCU keeps running, so
// re-plugging did not help either). Instead, only turn the clock back on and
// let es_usb_restart_task() (thread context, called from the housekeeping
// task) restart the driver through ChibiOS (stop -> start -> connect).
// This function can be called from interrupt context (USB auto-switch).
static volatile bool es_usb_restart_pending = false;

void es_restart_usb_driver(void) {
    md_rcu_enable_usb(RCU);
    es_usb_restart_pending = true;
}

void es_usb_restart_task(void) {
    if (!es_usb_restart_pending) {
        return;
    }
    es_usb_restart_pending = false;
    if (Keyboard_Info.Key_Mode != QMK_USB_MODE) {
        return; // switched away again before we got here
    }
    md_rcu_enable_usb(RCU);
    User_Usb_Init(); // HRC48 trimming from USB SOF
    restart_usb_driver(&USBD1);
}

void Usb_Disconnect(void) {
    ald_usb_int_unregister();
    usb_lld_disconnect_bus(0);

    md_rcu_enable_usb_reset(RCU);
    md_rcu_disable_usb_reset(RCU);
    md_rcu_disable_usb(RCU);
}

void User_Usb_Deinit(void) {
    md_rcu_enable_csu_reset(RCU);
    md_rcu_disable_csu_reset(RCU);
    md_rcu_disable_csu(RCU);
}

// ---------------------------------------------------------------------------
// Radio sleep in USB mode (RADIO_SLEEP_IN_USB, default off).
// The stock behaviour leaves the radio module awake while the keyboard is in
// USB mode. With this enabled, the module is put to sleep with the same
// command the library uses for wireless sleep (USER_KEYBOARD_SLEEP, wake line
// low) a few seconds after entering USB mode, and woken again (wake line high,
// mode re-synchronised) as soon as the keyboard leaves USB mode.
// Called from the housekeeping task (thread context).
// ---------------------------------------------------------------------------
#if RADIO_SLEEP_IN_USB
static bool     radio_asleep   = false;
static bool     radio_wake_low = false; // we drove the wake line low
static uint16_t radio_timer    = 0;

void es_radio_power_task(void) {
    if (Keyboard_Info.Key_Mode == QMK_USB_MODE) {
        if (radio_asleep || timer_elapsed(radio_timer) < 3000) {
            return;
        }
        radio_timer = timer_read(); // next attempt in 3 s if this one fails
        if (Init_Spi_Power_Up || Spi_Send_Recv_Flg || gpio_read_pin(ES_SPI_ACK_IO)) {
            return; // module busy or still booting
        }
        gpio_write_pin_low(ES_WUKEUP_IO);
        radio_wake_low = true;
        if (Spi_Ack_Send_Commad(USER_KEYBOARD_SLEEP) != SPI_IDLE) {
            return;
        }
        // The module raises its ACK line once it is asleep (about 1.2 ms).
        for (uint8_t i = 0; i < 50; i++) {
            wait_ms(1);
            if (!Spi_Send_Recv_Flg && gpio_read_pin(ES_SPI_ACK_IO)) {
                radio_asleep = true;
                break;
            }
        }
        if (!radio_asleep && Spi_Send_Recv_Flg == 1 && !gpio_read_pin(ES_SPI_ACK_IO)) {
            // No answer at all: do not leave the SPI link marked busy.
            __disable_irq();
            Spi_Send_Recv_Flg = 0;
            __enable_irq();
        }
    } else {
        radio_timer = timer_read();
        if (radio_wake_low) {
            radio_wake_low = false;
            radio_asleep   = false;
            __disable_irq(); // nothing can be in flight while the module slept
            Spi_Send_Recv_Flg = 0;
            __enable_irq();
            gpio_write_pin_high(ES_WUKEUP_IO);
            for (uint8_t i = 0; i < 100; i++) { // module ready: ACK back low
                if (!gpio_read_pin(ES_SPI_ACK_IO)) break;
                wait_ms(1);
            }
            Mode_Synchronization_Signal = true; // resend the wireless mode
        }
    }
}
#else
void es_radio_power_task(void) {}
#endif

// ---------------------------------------------------------------------------
// USB priority (USB_PRIORITY_ENABLE, default off; replaces USB_AUTO_SWITCH).
// - A working USB connection always wins: while the host has the keyboard
//   configured (or suspended), the mode switch and the wireless mode keys are
//   ignored.
// - Cable power while wireless: try USB; if the host has not configured the
//   keyboard within USB_PRIORITY_TIMEOUT ms (charger only), fall back to the
//   switch position and do not retry until the cable is plugged in again.
// - No cable power: the switch decides. Its USB position means "radio off".
// Called from the housekeeping task (thread context).
// ---------------------------------------------------------------------------
#if USB_PRIORITY_ENABLE
#    ifndef USB_PRIORITY_TIMEOUT
#        define USB_PRIORITY_TIMEOUT 5000
#    endif
static bool     usbp_gave_up       = false;
static uint16_t usbp_unconf_timer  = 0;
static uint16_t usbp_unplug_timer  = 0;

// A host sleeping with the keyboard connected shows as SUSPEND, but so does a
// cable with power and no host traffic (power-only cable, host switched off):
// the USB core reports suspend after 3 ms of bus idle even if the keyboard was
// never configured. Count SUSPEND only after a real configuration.
static bool usbp_was_configured = false;

static bool usbp_configured(void) {
    usb_configure_state_t st = usb_device_state_get_configure_state();
    if (st == USB_DEVICE_STATE_CONFIGURED) {
        usbp_was_configured = true;
        return true;
    }
    if (st == USB_DEVICE_STATE_SUSPEND) {
        return usbp_was_configured;
    }
    usbp_was_configured = false; // reset / unplugged: needs a new configuration
    return false;
}

bool es_usb_priority_active(void) {
    if (Keyboard_Info.Key_Mode != QMK_USB_MODE || !gpio_read_pin(ES_USB_POWER_IO)) {
        return false;
    }
    return usbp_configured() || timer_elapsed(usbp_unconf_timer) <= USB_PRIORITY_TIMEOUT;
}

bool es_mode_key_allowed(uint16_t keycode) {
    switch (keycode) {
        case QMK_KB_MODE_USB:
            return false; // the mode follows the switch and the USB host
        case QMK_KB_MODE_BLE1:
        case QMK_KB_MODE_BLE2:
        case QMK_KB_MODE_BLE3:
        case QMK_KB_BLE1_PAIR:
        case QMK_KB_BLE2_PAIR:
        case QMK_KB_BLE3_PAIR:
            // BT channel select / pairing: switch on BT and not on USB
            return !es_usb_priority_active() && Current_Mode_Switch_Position == MODE_SWITCH_BT && Keyboard_Info.Key_Mode == QMK_BLE_MODE;
        case QMK_KB_MODE_2P4G:
        case QMK_KB_2P4G_PAIR:
            // 2.4G pairing (hold): switch on 2.4G and not on USB
            return !es_usb_priority_active() && Current_Mode_Switch_Position == MODE_SWITCH_2P4G && Keyboard_Info.Key_Mode == QMK_2P4G_MODE;
        default:
            return true;
    }
}

static void usbp_show_mode(void) {
    Show_Mode_Indicator  = true;
    Mode_Indicator_Timer = timer_read();
}

static void usbp_enter_usb(void) {
    Keyboard_Info.Key_Mode = QMK_USB_MODE;
    Spi_Send_Commad(USER_SWITCH_USB_MODE);
    es_restart_usb_driver();
    Led_Rf_Pair_Flg = false;
    usbp_show_mode();
}

// Follow the physical switch: USB position = radio off, else 2.4G / BT.
static void usbp_apply_switch(void) {
    switch (Current_Mode_Switch_Position) {
        case MODE_SWITCH_2P4G:
            Usb_Disconnect();
            Keyboard_Info.Key_Mode = QMK_2P4G_MODE;
            break;
        case MODE_SWITCH_BT:
            Usb_Disconnect();
            Keyboard_Info.Key_Mode = QMK_BLE_MODE;
            if (Keyboard_Info.Ble_Channel < QMK_BLE_CHANNEL_1 || Keyboard_Info.Ble_Channel > QMK_BLE_CHANNEL_3) {
                Keyboard_Info.Ble_Channel = QMK_BLE_CHANNEL_1;
            }
            break;
        default: // radio off
            if (Keyboard_Info.Key_Mode != QMK_USB_MODE) {
                Keyboard_Info.Key_Mode = QMK_USB_MODE;
                es_restart_usb_driver();
            }
            Led_Rf_Pair_Flg = false;
            usbp_show_mode();
            return;
    }
    Mode_Synchronization(); // also re-sent by the radio task after waking it
    Led_Rf_Pair_Flg = true;
    usbp_show_mode();
}

void es_usb_priority_task(void) {
    bool vbus      = gpio_read_pin(ES_USB_POWER_IO);
    bool radio_pos = Current_Mode_Switch_Position != MODE_SWITCH_USB;

    if (!vbus) {
        usbp_gave_up        = false;
        usbp_was_configured = false;
        usbp_unconf_timer = timer_read();
        if (Keyboard_Info.Key_Mode == QMK_USB_MODE && radio_pos && timer_elapsed(usbp_unplug_timer) >= 500) {
            usbp_apply_switch(); // cable gone: back to the switch's radio mode
        }
        return;
    }
    usbp_unplug_timer = timer_read();

    if (Keyboard_Info.Key_Mode != QMK_USB_MODE) {
        if (!usbp_gave_up) {
            usbp_enter_usb(); // cable plugged in while wireless: try USB
            usbp_unconf_timer = timer_read();
        }
        return;
    }

    if (usbp_configured() || !radio_pos) {
        usbp_unconf_timer = timer_read();
        return;
    }
    if (timer_elapsed(usbp_unconf_timer) > USB_PRIORITY_TIMEOUT) {
        usbp_gave_up = true; // no host (charger): stay on the radio
        usbp_apply_switch();
    }
}
#else
bool es_usb_priority_active(void) { return false; }
bool es_mode_key_allowed(uint16_t keycode) { (void)keycode; return true; }
void es_usb_priority_task(void) {}
#endif

// ============================================================================
// Battery saver (all off by default; the board's config.h turns them on):
//   IDLE_SLEEP_TIMEOUT   ms without key presses before the keyboard is put to
//                        sleep in 2.4G/BT mode when no cable is plugged in
//   BATTERY_RGB_TIMEOUT  RGB timeout used while no cable is plugged in
//                        (RGB_MATRIX_TIMEOUT applies with a cable)
//   BATTERY_RGB_MAX_VAL  brightest any LED channel may be on battery (0..255);
//                        brighter pixels are scaled down, keeping their colour
// "No cable" = no VBUS on ES_USB_POWER_IO for 500 ms.
// ============================================================================
uint8_t es_rgb_battery_cap = 0; // read by rgb_matrix_driver_set_color()

#if IDLE_SLEEP_TIMEOUT > 0 || BATTERY_RGB_TIMEOUT > 0 || BATTERY_RGB_MAX_VAL > 0
#    if IDLE_SLEEP_TIMEOUT > 0
// Undo what User_Sleep() switched off (LED power comes back with the next frame)
static void es_sleep_cancel(void) {
    User_Wakeup();
    gpio_write_pin_high(ES_SDB_POWER_IO);
}
#    endif

void es_battery_saver_task(void) {
    static bool     on_battery   = false;
    static bool     initialised  = false;
    static uint32_t vbus_changed = 0;
    bool            vbus         = gpio_read_pin(ES_USB_POWER_IO);

    // Debounced cable state
    if (!initialised || vbus != !on_battery) {
        if (!initialised || timer_elapsed32(vbus_changed) >= 500) {
            initialised = true;
            on_battery  = !vbus;
#    if BATTERY_RGB_MAX_VAL > 0
            es_rgb_battery_cap = on_battery ? BATTERY_RGB_MAX_VAL : 0;
#    endif
        }
    } else {
        vbus_changed = timer_read32();
    }

#    if BATTERY_RGB_TIMEOUT > 0 && defined(RGB_MATRIX_ENABLE)
    // RGB off after BATTERY_RGB_TIMEOUT ms idle on battery (standard QMK only
    // has the compile-time RGB_MATRIX_TIMEOUT, which then applies on a cable).
    // Uses the RGB matrix suspend state; only released if we set it, so USB
    // suspend handling is left alone.
    {
        static bool rgb_off = false;
        bool        want    = on_battery && last_input_activity_elapsed() > BATTERY_RGB_TIMEOUT;
        if (want != rgb_off) {
            rgb_off = want;
            rgb_matrix_set_suspend_state(want);
        }
    }
#    endif

#    if IDLE_SLEEP_TIMEOUT > 0
    // Forced sleep: the same path the radio module uses when it asks the
    // keyboard to sleep (wake line low, SLEEP command from the 2 ms ISR,
    // PASS -> System_Sleep_Mode -> low-power idle hook, a key wakes it up).
    static bool     attempt      = false;
    static uint32_t attempt_time = 0;
    static bool     slept        = false;

    if (Keyboard_Status.System_Sleep_Mode) {
        attempt = false; // asleep: the wake-up re-initialises everything
        slept   = true;
        return;
    }
    if (slept) {
        // Just woke up: give it at least 30 s before trying again
        slept        = false;
        attempt_time = timer_read32();
        if (!attempt_time) attempt_time = 1;
    }
    if (attempt) {
        if (!Keyboard_Status.System_Work_Status) {
            // Refused, or it slept and has woken up again: release the wake
            // line, wait at least 30 s before the next attempt
            attempt      = false;
            attempt_time = timer_read32();
            if (!attempt_time) attempt_time = 1;
            es_sleep_cancel();
        } else if (timer_elapsed32(attempt_time) > 5000) {
            // No answer: give up this attempt
            osalSysLock();
            Keyboard_Status.System_Work_Status = 0;
            osalSysUnlock();
            attempt = false;
            es_sleep_cancel();
        }
        return;
    }
    if (!on_battery || Keyboard_Info.Key_Mode == QMK_USB_MODE) return;
    if (last_input_activity_elapsed() < IDLE_SLEEP_TIMEOUT) return;
    if (attempt_time && timer_elapsed32(attempt_time) < 30000) return; // retry spacing
    if (Init_Spi_Power_Up || Test_Led || Keyboard_Status.System_Work_Status || !Usb_Change_Mode_Wakeup) return;

    osalSysLock();
    if (!Spi_Send_Recv_Flg && !gpio_read_pin(ES_SPI_ACK_IO)) {
        User_Sleep();
        Keyboard_Status.System_Work_Status = 1;
        attempt      = true;
        attempt_time = timer_read32();
        if (!attempt_time) attempt_time = 1;
    }
    osalSysUnlock();
#    endif
}
#else
void es_battery_saver_task(void) {}
#endif
