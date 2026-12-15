/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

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

/*
 * Port of the moNa2 ZMK keymap (thomaskkk/zmk-config-moNa2-v2, dongle branch,
 * config/mona2.keymap) to the Keyball39. The Game layers are not ported.
 *
 * The Keyball39 has no inner column, so the moNa2 inner keys are placed as:
 *   - Base:      Cedilla moved to the Symbols layer (bottom-left outer key).
 *                [ and ] are already on the Symbols layer.
 *   - Nav:       Scroll Lock dropped.
 *   - Function:  Vol Up / Vol Down moved to the right home row, F16 dropped.
 * The moNa2 Bluetooth / output keys on the Function layer are replaced with
 * Keyball trackball controls (CPI, scroll speed, save, bootloader).
 */

#include QMK_KEYBOARD_H

#include "quantum.h"
#include "achordion.h"

enum layers {
    _COLEMAK = 0,
    _NAV,
    _SYM,
    _FUNC,
};

enum custom_keycodes {
    SPC_GRV = KEYBALL_SAFE_RANGE, // ` then Space (literal ` with US-Intl dead keys)
    SPC_CIRC,                     // ^ then Space
    SPC_TILD,                     // ~ then Space
    SPC_QUOT,                     // ' then Space
    SPC_DQUO,                     // " then Space
    CEDIL,                        // ' then c  (ç with US-Intl dead keys)
};

// Base layer home-row mods
#define HM_A LGUI_T(KC_A)
#define HM_R LALT_T(KC_R)
#define HM_S LCTL_T(KC_S)
#define HM_T LSFT_T(KC_T)
#define HM_N RSFT_T(KC_N)
#define HM_E RCTL_T(KC_E)
#define HM_I LALT_T(KC_I)
#define HM_O RGUI_T(KC_O)

// Navigation layer numpad mods
#define HN_4 RSFT_T(KC_4)
#define HN_5 RCTL_T(KC_5)
#define HN_6 LALT_T(KC_6)
#define HN_SLSH RGUI_T(KC_SLSH)

// Thumbs
#define TH_TAB LT(_NAV, KC_TAB)
#define TH_SPC LSFT_T(KC_SPC)
#define TH_BSPC RSFT_T(KC_BSPC)
#define TH_ENT LT(_SYM, KC_ENT)
#define TH_DEL LT(_FUNC, KC_DEL)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_COLEMAK] = LAYOUT_universal(
    KC_Q     , KC_W     , KC_F     , KC_P     , KC_B     ,                            KC_J     , KC_L     , KC_U     , KC_Y     , KC_SCLN  ,
    HM_A     , HM_R     , HM_S     , HM_T     , KC_G     ,                            KC_M     , HM_N     , HM_E     , HM_I     , HM_O     ,
    KC_Z     , KC_X     , KC_C     , KC_D     , KC_V     ,                            KC_K     , KC_H     , KC_COMM  , KC_DOT   , KC_SLSH  ,
    LSA(KC_TAB),LALT(KC_TAB),KC_BTN2,KC_BTN1  , TH_TAB   , TH_SPC   ,      TH_BSPC  , TH_ENT   , XXXXXXX  , XXXXXXX  , XXXXXXX  , TH_DEL
  ),

  [_NAV] = LAYOUT_universal(
    C(G(KC_LEFT)),C(S(KC_TAB)),KC_UP,C(KC_TAB),C(G(KC_RGHT)),                         KC_PLUS  , KC_7     , KC_8     , KC_9     , KC_ASTR  ,
    KC_HOME  , KC_LEFT  , KC_DOWN  , KC_RGHT  , KC_PGUP  ,                            KC_MINS  , HN_4     , HN_5     , HN_6     , HN_SLSH  ,
    KC_END   , KC_PSCR  , KC_CALC  , KC_INS   , KC_PGDN  ,                            KC_DOT   , KC_1     , KC_2     , KC_3     , KC_ENT   ,
    _______  , _______  , _______  , _______  , _______  , _______  ,      _______  , KC_0     , _______  , _______  , _______  , _______
  ),

  [_SYM] = LAYOUT_universal(
    KC_EXLM  , KC_AT    , KC_HASH  , KC_DLR   , KC_PERC  ,                            KC_CIRC  , KC_AMPR  , KC_ASTR  , KC_LPRN  , KC_RPRN  ,
    SPC_GRV  , SPC_CIRC , SPC_TILD , SPC_QUOT , SPC_DQUO ,                            KC_DQUO  , KC_QUOT  , KC_TILD  , KC_CIRC  , KC_GRV   ,
    KC_PIPE  , KC_EQL   , KC_PLUS  , KC_MINS  , KC_UNDS  ,                            KC_LCBR  , KC_RCBR  , KC_LBRC  , KC_RBRC  , KC_BSLS  ,
    CEDIL    , _______  , KC_BTN3  , KC_BTN2  , KC_BTN4  , KC_BTN5  ,      _______  , _______  , _______  , _______  , _______  , _______
  ),

  [_FUNC] = LAYOUT_universal(
    KC_F1    , KC_F2    , KC_F3    , KC_F4    , KC_F5    ,                            CPI_D1K  , CPI_D100 , CPI_I100 , CPI_I1K  , KBC_SAVE ,
    KC_F6    , KC_F7    , KC_F8    , KC_F9    , KC_F10   ,                            KC_VOLU  , KC_VOLD  , SCRL_DVD , SCRL_DVI , QK_BOOT  ,
    KC_F11   , KC_F12   , KC_F13   , KC_F14   , KC_F15   ,                            KC_MUTE  , KC_MPRV  , KC_MNXT  , KC_MPLY  , _______  ,
    _______  , _______  , _______  , _______  , _______  , _______  ,      _______  , _______  , _______  , _______  , _______  , _______
  ),
};
// clang-format on

// ---------------------------------------------------------------------------
// Combos (moNa2 base-layer combos, Game combos left out)
// ---------------------------------------------------------------------------

const uint16_t PROGMEM combo_esc[]   = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM combo_bspc[]  = {KC_P, KC_B, COMBO_END};
const uint16_t PROGMEM combo_del[]   = {HM_T, KC_G, COMBO_END};
const uint16_t PROGMEM combo_ent[]   = {KC_D, KC_V, COMBO_END};
const uint16_t PROGMEM combo_cword[] = {TH_SPC, TH_BSPC, COMBO_END};

combo_t key_combos[] = {
    COMBO(combo_esc, KC_ESC),
    COMBO(combo_bspc, KC_BSPC),
    COMBO(combo_del, KC_DEL),
    COMBO(combo_ent, KC_ENT),
    COMBO(combo_cword, CW_TOGG),
};

// Like the ZMK combos, only fire them on the base layer.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return get_highest_layer(layer_state) == _COLEMAK;
}

// ---------------------------------------------------------------------------
// Tap-hold tuning (mirrors the ZMK hold-tap settings)
// ---------------------------------------------------------------------------

static bool is_home_row_mod(uint16_t keycode) {
    switch (keycode) {
        case HM_A: case HM_R: case HM_S: case HM_T:
        case HM_N: case HM_E: case HM_I: case HM_O:
            return true;
    }
    return false;
}

static bool is_nav_mod(uint16_t keycode) {
    switch (keycode) {
        case HN_4: case HN_5: case HN_6: case HN_SLSH:
            return true;
    }
    return false;
}

// hml/hmr/hmn: 280 ms; thumb mod-taps and layer-taps: 200 ms.
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    if (is_home_row_mod(keycode) || is_nav_mod(keycode)) {
        return 280;
    }
    return TAPPING_TERM;
}

// quick-tap: hml/hmr/thumb mods 175 ms, hmn 150 ms, layer-taps off.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    if (is_nav_mod(keycode)) {
        return 150;
    }
    if (IS_QK_LAYER_TAP(keycode)) {
        return 0;
    }
    return QUICK_TAP_TERM;
}

// ZMK "balanced" flavor == QMK permissive hold (all mod-taps).
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_MOD_TAP(keycode);
}

// ZMK "hold-preferred" flavor for the layer-taps (Tab / Enter / Del).
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_LAYER_TAP(keycode);
}

// ---------------------------------------------------------------------------
// Achordion: positional hold-taps (hold-trigger-key-positions) and
// require-prior-idle-ms for the home-row mods.
// ---------------------------------------------------------------------------

static bool is_thumb(const keyrecord_t *record) {
    return record->event.key.row % (MATRIX_ROWS / 2) == 3;
}

bool achordion_chord(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode, keyrecord_t *other_record) {
    if (is_home_row_mod(tap_hold_keycode)) {
        // hold-trigger-on-release: stacking mods on the same hand is allowed.
        if (is_home_row_mod(other_keycode)) {
            return true;
        }
        // Opposite hand or any thumb key triggers the hold.
        return is_thumb(other_record) || achordion_opposite_hands(tap_hold_record, other_record);
    }
    if (is_nav_mod(tap_hold_keycode)) {
        // hmn: only keys on the left hand (no thumbs) trigger the hold.
        return !is_thumb(other_record) && achordion_opposite_hands(tap_hold_record, other_record);
    }
    return true;
}

uint16_t achordion_timeout(uint16_t tap_hold_keycode) {
    if (is_home_row_mod(tap_hold_keycode) || is_nav_mod(tap_hold_keycode)) {
        return 280;
    }
    return 0; // Achordion off for thumb mod-taps and layer-taps.
}

// require-prior-idle-ms = 150 for hml/hmr; hmn has none.
uint16_t achordion_streak_chord_timeout(uint16_t tap_hold_keycode, uint16_t next_keycode) {
    return is_home_row_mod(tap_hold_keycode) ? 150 : 0;
}

// ZMK counts any key press towards the idle time, not only letters.
bool achordion_streak_continue(uint16_t keycode) {
    return !(get_mods() & (MOD_MASK_CG | MOD_BIT(KC_LALT)));
}

// ---------------------------------------------------------------------------

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_achordion(keycode, record)) {
        return false;
    }

    if (record->event.pressed) {
        switch (keycode) {
            case SPC_GRV:  tap_code16(KC_GRV);  tap_code(KC_SPC); return false;
            case SPC_CIRC: tap_code16(KC_CIRC); tap_code(KC_SPC); return false;
            case SPC_TILD: tap_code16(KC_TILD); tap_code(KC_SPC); return false;
            case SPC_QUOT: tap_code16(KC_QUOT); tap_code(KC_SPC); return false;
            case SPC_DQUO: tap_code16(KC_DQUO); tap_code(KC_SPC); return false;
            case CEDIL:    tap_code16(KC_QUOT); tap_code(KC_C);   return false;
        }
    }
    return true;
}

void matrix_scan_user(void) {
    achordion_task();
}

layer_state_t layer_state_set_user(layer_state_t state) {
    // Trackball scrolls while the Navigation layer is held (vertical only:
    // Keyball's default scroll snap mode drops horizontal scrolling).
    keyball_set_scroll_mode(get_highest_layer(state) == _NAV);
    return state;
}

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
