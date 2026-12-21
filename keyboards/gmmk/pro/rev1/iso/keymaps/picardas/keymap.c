/* Copyright 2021 Glorious, LLC <salman@pcgamingrace.com>
   Copyright 2021 Jonavin Eng @Jonavin
   Copyright 2022 Eskers

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

// Keyboard layers
enum custom_layers {
    _QWERTY,
    _FN,
};

enum custom_keycodes {
    CW_SHFT = SAFE_RANGE,
    MAC_UK,
};

// Shiftx2 Caps Word toggle (off by default; FN + Caps)
static bool shift_caps_word_enabled = false;

bool caps_word_shift_enabled(void) {
    return shift_caps_word_enabled;
}

// Auto-enabled on macOS so UK PC keycaps work under macOS "British" (override via FN + M)
static bool     macos_uk_remap   = false;
static uint16_t mac_uk_active[5] = {KC_NO};

bool process_detected_host_os_user(os_variant_t detected_os) {
    macos_uk_remap = (detected_os == OS_MACOS || detected_os == OS_IOS);
    return true;
}

static bool handle_mac_uk_key(uint8_t slot, uint16_t replacement, keyrecord_t *record) {
    if (record->event.pressed) {
        if (replacement == KC_NO) {
            return true;
        }
        mac_uk_active[slot] = replacement;
        register_code16(replacement);
        return false;
    }
    if (mac_uk_active[slot] != KC_NO) {
        unregister_code16(mac_uk_active[slot]);
        mac_uk_active[slot] = KC_NO;
        return false;
    }
    return true;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
          KC_ESC,           KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,           LT(_FN, KC_MUTE),
          KC_GRV,           KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,          KC_HOME,
          KC_TAB,           KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC,                   KC_PGUP,
          LT(0, KC_CAPS),   KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_NUHS, KC_ENT,           KC_PGDN,
          KC_LSFT,          KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,          KC_RSFT, KC_UP,   KC_END,
          KC_LGUI,          KC_LALT, KC_LCTL,                            KC_SPC,                             KC_RCTL, KC_LALT, KC_RGUI, KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [_FN] = LAYOUT(
          QK_BOOT,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, EE_CLR,           _______,
          _______,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, RM_NEXT,          RM_HUEU,
          _______,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,                   RM_HUED,
          CW_SHFT,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          RM_SATU,
          _______,          _______, _______, _______, _______, _______, _______, _______, MAC_UK,  _______, _______, _______,          _______, RM_VALU, RM_SATD,
          _______,          _______, _______,                            _______,                            _______, _______, _______, RM_SPDD, RM_VALD, RM_SPDU
    ),

};

// clang-format on
#if defined(ENCODER_MAP_ENABLE)
    const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [_QWERTY] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [_FN] = { ENCODER_CCW_CW(_______, _______) },
};
#endif

// Indicate if caps lock is on
#ifdef RGB_MATRIX_ENABLE
bool rgb_matrix_indicators_user(void) {
    // Get the current Caps Lock state
    bool caps_lock_on = host_keyboard_led_state().caps_lock;

    // Handle Caps Lock indicator: Tab + Caps keys, plus the left/right side strips (LED1-LED16)
    if (caps_lock_on) {
        static const uint8_t caps_lock_leds[] = {
            2,  3,                                  // Tab, Caps Lock
            68, 71, 74, 77, 81, 84, 88, 92,          // Left side strip (LED1-LED8)
            69, 72, 75, 78, 82, 85, 89, 93           // Right side strip (LED9-LED16)
        };
        for (uint8_t i = 0; i < sizeof(caps_lock_leds); i++) {
            rgb_matrix_set_color(caps_lock_leds[i], RGB_YELLOW);
        }
    }

    return false; // suppress keyboard-level indicators
}
#endif

bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LT(0, KC_CAPS):
            if (record->tap.count == 0) {
                // Hold: Apple Fn (0xFF/0x03, ignored on Windows); tap: KC_CAPS
                uint8_t fn_state = record->event.pressed ? 1 : 0;
                keyboard_report->reserved = fn_state;
#ifdef NKRO_ENABLE
                nkro_report->reserved = fn_state;
#endif
                send_keyboard_report();
                return false;
            }
            return true;
        case CW_SHFT:
            if (record->event.pressed) {
                shift_caps_word_enabled = !shift_caps_word_enabled;
                if (!shift_caps_word_enabled) {
                    caps_word_off();
                }
            }
            return false;
        case MAC_UK:
            if (record->event.pressed) {
                macos_uk_remap = !macos_uk_remap;
            }
            return false;
        case KC_NUBS: // \ / | -> KC_BSLS on Apple ISO British
            return handle_mac_uk_key(0, macos_uk_remap ? KC_BSLS : KC_NO, record);
        case KC_2: { // Shift+2 -> " (Shift+')
            uint8_t mods       = get_mods();
            bool    shift_only = (mods & MOD_MASK_SHIFT) && !(mods & MOD_MASK_CAG);
            return handle_mac_uk_key(1, (macos_uk_remap && shift_only) ? KC_QUOT : KC_NO, record);
        }
        case KC_QUOT: { // Shift+' -> @ (Shift+2)
            uint8_t mods       = get_mods();
            bool    shift_only = (mods & MOD_MASK_SHIFT) && !(mods & MOD_MASK_CAG);
            return handle_mac_uk_key(2, (macos_uk_remap && shift_only) ? KC_2 : KC_NO, record);
        }
        case KC_NUHS: { // # -> ROpt+3 (tap to avoid ROpt bleed on rollover), Shift+# (~) -> Shift+KC_NUBS
            uint8_t mods = get_mods();
            if (macos_uk_remap && !(mods & MOD_MASK_CAG)) {
                if (mods & MOD_MASK_SHIFT) {
                    return handle_mac_uk_key(3, KC_NUBS, record);
                }
                if (record->event.pressed) {
                    tap_code16(RALT(KC_3));
                    return false;
                }
            }
            return handle_mac_uk_key(3, KC_NO, record);
        }
        case KC_GRV: { // ` -> KC_NUBS (keeps Cmd+` working); Shift+` (¬) -> ROpt+L
            uint8_t mods       = get_mods();
            bool    shift_only = (mods & MOD_MASK_SHIFT) && !(mods & MOD_MASK_CAG);
            if (record->event.pressed && macos_uk_remap && shift_only) {
                del_mods(MOD_MASK_SHIFT);
                tap_code16(RALT(KC_L));
                set_mods(mods);
                return false;
            }
            return handle_mac_uk_key(4, macos_uk_remap ? KC_NUBS : KC_NO, record);
        }
        default:
            return true;
    }
}
