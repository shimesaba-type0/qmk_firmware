/* Copyright 2019 'Takashi Kono'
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

#include QMK_KEYBOARD_H

/*
 * 2026-12 に今の QMK 用に書き直した版。元は shimesaba-type0/qmk_firmware の
 * ore_no_te ブランチ (2020-10-04, ba076e8) の同名 keymap。
 * 当時のビルドと同じ動きになるように、次の書き方だけ変えている。
 *  - LT() は「タップ側は修飾なしの基本キー、レイヤーは下位4ビット」だけを使う。
 *    元の LT(_META, G(KC_SPC)) / LT(_SYMB, C(KC_SPC)) はタップで Space だけ、
 *    LT(SYMB, KC_DEL) と LT(KC_RCTL, KC_RALT) は押している間 _SYMB（レイヤー4）
 *    だったので、そのとおりに書いている。
 *  - EEP_RST -> EE_CLR, RESET -> QK_BOOT, KC_MHEN/KC_HENK/KC_JYEN -> KC_INT5/KC_INT4/KC_INT3
 *  - META の上段でレイヤー番号 (_BASE/_ARROW/_ECLYN) がキーとして置かれていた所は
 *    何も起きなかったので XXXXXXX にしている。
 */



enum layer_number {
    _BASE,
    _ECLYN,     // Eucalyn Custom layout
    _ARROW,     // Arrow
    _META,
    _SYMB
};

enum custom_keycodes {
  BASE = SAFE_RANGE,
  ECLYN,
  ARROW,
  META,
  SYMB,
};



const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/* BASE
 * ,-----------------------------------------.                 ,-----------------------------------------.
 * | Esc  |   1  |   2  |   3  |   4  |   5  |                 |   6  |   7  |   8  |   9  |   0  |  -   |
 * |------+------+------+------+------+------.                 |------+------+------+------+------+------|
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                 |   Y  |   U  |   I  |   O  |   P  |  \   |
 * |------+------+------+------+------+------+------.   ,-------------+------+------+------+------+------|
 * | Ctrl |   A  |   S  |   D  |   F  |   G  |  ~   |   |  =   |   H  |   J  |   K  |   L  |   ;  |  -   |
 * |------+------+------+------+------+------+------|   |------|------+------+------+------+------+------|
 * | Sft  |   Z  |   X  |   C  |   V  |   B  |  [   |   |  ]   |   N  |   M  |   ,  |   .  |   /  |\/Sft |
 * `------+------+------+------+------+------+------'   `------+------+------+------+------+------+------|
 *               | G+S/ |C+S/  |Space/|Tab/  |                 |BS/   |Enter/| SYMB/|RCTL/ |
 *               | META |~SYMB |LCtrl |Shift |                 |Shift |~META |  DEL | RALT |
 *               `---------------------------'                 `---------------------------'
 */

  [_BASE] = LAYOUT( \
    KC_ESC,  KC_1, KC_2, KC_3, KC_4, KC_5,                   KC_6, KC_7, KC_8,    KC_9,   KC_0,    KC_MINS, \
    KC_TAB,  KC_Q, KC_W, KC_E, KC_R, KC_T,                   KC_Y, KC_U, KC_I,    KC_O,   KC_P,    KC_BSLS, \
    KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_GRV,      KC_EQL,  KC_H, KC_J, KC_K,    KC_L,   KC_SCLN, KC_MINS, \
    KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_LBRC,     KC_RBRC, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, \
    /* Left thumb keys */
    LT(_META, KC_SPC),   LT(_SYMB, KC_SPC), LCTL_T(KC_SPC), SFT_T(KC_TAB), \
                                                        /* Right thumb key */
                                                        SFT_T(KC_BSPC), LT(_META, KC_ENT), LT(_SYMB, KC_DEL), LT(_SYMB, KC_RALT) \
  ),

/* EUCALYN Custom
 * ,-----------------------------------------.                 ,-----------------------------------------.
 * | Esc  |   1  |   2  |   3  |   4  |   5  |                 |   6  |   7  |   8  |   9  |   0  |  -   |
 * |------+------+------+------+------+------.                 |------+------+------+------+------+------|
 * | TAB  |   Q  |  W   |   ,  |   .  |   ;  |                 |   M  |   R  |   D  |   Y  |   P  |  \   |
 * |------+------+------+------+------+------+------.   ,-------------+------+------+------+------+------|
 * | LCTL |   A  |  O   |   E  |   I  |   U  |  ~   |   |  =   |   H  |   J  |   K  |   L  |   N  |  '   |
 * |------+------+------+------+------+------+------|   |------|------+------+------+------+------+------|
 * | LSFT |   Z  |  X   |   C  |   V  |   F  |  [   |   |  ]   |   B  |   G  |   T  |   S  |   /  | RSFT |
 * `------+------+------+------+------+------+------'   `------+------+------+------+------+------+------|
 *               | META/|ESC/  |Space/|Tab/  |                 |BS/   |Enter/| SYMB/|RCTL/ |
 *               |      |~SYMB |LCtrl |Shift |                 |Shift |~META |  DEL | RALT |
 *               `---------------------------'                 `---------------------------'
 */


  [_ECLYN] = LAYOUT( \
     KC_ESC, KC_1, KC_2,     KC_3,    KC_4,     KC_5,                      KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, \
     KC_TAB, KC_Q, KC_W,     KC_COMM, KC_DOT,   KC_SCLN,                   KC_M,    KC_R,    KC_D,    KC_Y,    KC_P,    KC_BSLS, \
    KC_LCTL, KC_A, KC_O,     KC_E,    KC_I,     KC_U,    KC_GRV,  KC_EQL,  KC_H,    KC_J,    KC_K,    KC_L,    KC_N,    KC_QUOT, \
    KC_LSFT, KC_Z, KC_X,     KC_C,    KC_V,     KC_F,    KC_LBRC, KC_RBRC, KC_B,    KC_G,    KC_T,    KC_S,    KC_SLSH, KC_RSFT, \
                   _______,  _______, _______, _______,                    _______, _______, _______, _______ \
  ),


/* ARROW
 * ,-----------------------------------------.                 ,-----------------------------------------.
 * | ESC  |      |      |      |      |      |                 |      |      |      |      |EEPRST|Reset |
 * |------+------+------+------+------+------.                 |------+------+------+------+------+------|
 * |      |      |      |      |      |      |                 |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------.   ,-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   |      | Left | Down | Up   |Right |      |      |
 * |------+------+------+------+------+------+------|   |------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   |      |      |      |      |      |      |      |
 * `------+------+------+------+------+------+------'   `------+------+------+------+------+------+------|
 *               | META/|ESC/  |Space/|Tab/  |                 |BS/   |Enter/| SYMB/|RCTL/ |
 *               |      |~SYMB |LCtrl |Shift |                 |Shift |~META |  DEL | RALT |
 *               `---------------------------'                 `---------------------------'
 */


 [_ARROW] = LAYOUT( \
   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  EE_CLR, QK_BOOT, \
   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, \
   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX, \
   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, \
                     _______, _______, _______, _______,                   _______, _______, _______, _______ \
 ),


/* META
 * ,-----------------------------------------.                 ,-----------------------------------------.
 * | Esc  |      |      |ARROW |ECLYN | BASE |                 | HOME |  END | CAPS |PrtSc |EEPRST|Reset |
 * |------+------+------+------+------+------.                 |------+------+------+------+------+------|
 * | Tab  |   1  |   2  |   3  |   4  |   5  |                 |   6  |   7  |   8  |   9  |   0  |  |   |
 * |------+------+------+------+------+------+------.   ,-------------+------+------+------+------+------|
 * | Ctrl |      |   .  |Muhen |Henk  |      |  +   |   |  -   | Left | Down | Up   |Right |   .  |  -   |
 * |------+------+------+------+------+------+------|   |------|------+------+------+------+------+------|
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  *   |   |  /   |  F7  |  F8  |  F9  | F10  | F11  | F12  |
 * `------+------+------+------+------+------+------'   `------+------+------+------+------+------+------|
 *               | META/|ESC/  |Space/|Tab/  |                 |BS/   |Enter/| SYMB/|RCTL/ |
 *               |      |~SYMB |LCtrl |Shift |                 |Shift |~META |  DEL | RALT |
 *               `---------------------------'                 `---------------------------'
 */
 [_META] = LAYOUT( \
     _______, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, BASE,                          KC_HOME, KC_END,  KC_LCAP, KC_PSCR,  EE_CLR, QK_BOOT, \
     _______, KC_1,    KC_2,    KC_3,     KC_4,    KC_5,                          KC_6,    KC_7,    KC_8,    KC_9,     KC_0,    KC_PIPE, \
     _______, XXXXXXX, KC_DOT,  KC_INT5,  KC_INT4, XXXXXXX, KC_PLUS,     KC_MINS, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_DOT,  _______, \
     KC_F1,   KC_F2,   KC_F3,    KC_F4,   KC_F5,   KC_F6,   KC_ASTR,     KC_SLSH, KC_F7,   KC_F8,   KC_F9,   KC_F10,   KC_F11,  KC_F12, \
                       _______, _______,  _______, _______,                       _______, _______, _______, _______ \
 ),

/* SYMB
 * ,-----------------------------------------.                 ,-----------------------------------------.
 * | Esc  |      |      | CAPS |Prtsc |      |                 |      |      |      |      |EEPRST|Reset |
 * |------+------+------+------+------+------.                 |------+------+------+------+------+------|
 * | Tab  |   !  |   @  |   #  |   $  |   %  |                 |   ^  |   &  |   *  |   `  |   ~  |  |   |
 * |------+------+------+------+------+------+------.   ,-------------+------+------+------+------+------|
 * | Ctrl |      |   `  |   ~  |      |      |  (   |   |  )   |   "  |   :  |   -  |  _   |  /   | JPY  |
 * |------+------+------+------+------+------+------|   |------|------+------+------+------+------+------|
 * |      |      | APP  | GUI  |      |      |  [   |   |  ]   |      |   '  |      |      |  ?   |\/Sft |
 * `------+------+------+------+------+------+------'   `------+------+------+------+------+------+------|
 *               | META/|ESC/  |Space/|Tab/  |                 |BS/   |Enter/| SYMB/|RCTL/ |
 *               |      |~SYMB |LCtrl |Shift |                 |Shift |~META |  DEL | RALT |
 *               `---------------------------'                 `---------------------------'
 */
 [_SYMB] = LAYOUT( \
     _______, XXXXXXX,  XXXXXXX, XXXXXXX,   XXXXXXX,   XXXXXXX,                   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, EE_CLR,   QK_BOOT, \
     _______, KC_EXLM,  KC_AT,   KC_HASH,   KC_DLR,    KC_PERC,                   KC_CIRC, KC_AMPR, KC_ASTR, KC_GRV,  S(KC_GRV), S(KC_BSLS), \
     _______, XXXXXXX,  XXXXXXX, KC_GRV,    S(KC_GRV), XXXXXXX, KC_LPRN, KC_RPRN, KC_DQT,  KC_COLN, KC_MINS, KC_UNDS, KC_SLSH,   KC_INT3, \
     XXXXXXX, XXXXXXX,  KC_APP,  KC_LGUI,   XXXXXXX,   XXXXXXX, KC_LBRC, KC_RBRC, XXXXXXX, KC_QUOT, XXXXXXX, XXXXXXX, KC_QUES,   KC_RSFT, \
                        _______, _______,   _______,   _______,                   _______, _______, _______, _______ \
 ),

};


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
 switch (keycode) {
   case BASE:
     if (record->event.pressed) {
       // when keycode QMKBEST is pressed
       // SEND_STRING("This is BASE layer");
       set_single_persistent_default_layer(1UL<<_BASE);
     }
     return false;
     break;
   case ECLYN:
     if (record->event.pressed) {
       // when keycode ARROW is pressed
       // SEND_STRING("Change layer to EUCALYN");
       set_single_persistent_default_layer(1UL<<_ECLYN);
     }
     return false;
     break;
   case ARROW:
     if (record->event.pressed) {
       // when keycode ARROW is pressed
       // SEND_STRING("Change layer to ARROW");
       set_single_persistent_default_layer(1UL<<_ARROW);
     }
     return false;
     break;
   case META:
     if (record->event.pressed) {
       // when keycode QMKURL is pressed
       layer_on(_META);
     } else {
       // when keycode QMKURL is released
       layer_off(_META);
     }
     return false;
     break;
   case SYMB:
     if (record->event.pressed) {
       // when keycode QMKURL is pressed
       layer_on(_SYMB);
     } else {
       // when keycode QMKURL is released
       layer_off(_SYMB);
     }
     return false;
     break;
 }
 return true;
}
