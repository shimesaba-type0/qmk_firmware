// Copyright 2026 Takashi Kono
// SPDX-License-Identifier: GPL-2.0-or-later
//
// 俺の手 v2 の配列。v1 の default_win_us を元に、数字段なしの 25 キー×2 に組み直したもの。
//
// LAYOUT の並び（片手 4 段、左手 → 右手の順）
//   段0: Tab Q W E R T            | Y U I O P \            （左 col0-5 | 右 col5-0）
//   段1: Ctrl A S D F G ~         | = H J K L ; '          （左 col0-6 | 右 col6-0）
//   段2: Win Z X C V B [          | ] N M , . / RAlt       （左 col0-6 | 右 col6-0）
//   段3: Esc 押込 親指外 親指中 親指内 | 親指内 親指中 親指外 押込 -
//        （Esc と押し込みは小指・薬指列のいちばん上。親指は外側→内側）

#include QMK_KEYBOARD_H

enum layer_number { _BASE, _ECLYN, _META, _SYMB };

// 左親指外側: 押している間 META、タップで Win+Space（OS の入力切替）
#define META_GSP LT(_META, KC_SPC)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_TAB,  KC_Q, KC_W, KC_E, KC_R, KC_T,                    KC_Y,    KC_U, KC_I, KC_O,    KC_P,    KC_BSLS,
        KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_GRV,   KC_EQL,  KC_H,    KC_J, KC_K, KC_L,    KC_SCLN, KC_QUOT,
        KC_LGUI, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_LBRC,  KC_RBRC, KC_N,    KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RALT,
        KC_ESC,  KC_MUTE, META_GSP, LCTL_T(KC_SPC), SFT_T(KC_TAB),
                                  SFT_T(KC_BSPC), LT(_META, KC_ENT), LT(_SYMB, KC_DEL), KC_MPLY, KC_MINS
    ),
    // Eucalyn（v1 の ECLYN をそのまま移したもの）
    [_ECLYN] = LAYOUT(
        KC_TAB,  KC_Q, KC_W, KC_COMM, KC_DOT, KC_SCLN,                KC_M,    KC_R, KC_D, KC_Y, KC_P,    KC_BSLS,
        KC_LCTL, KC_A, KC_O, KC_E,    KC_I,   KC_U,   KC_GRV,  KC_EQL,  KC_H,    KC_J, KC_K, KC_L, KC_N,    KC_QUOT,
        KC_LSFT, KC_Z, KC_X, KC_C,    KC_V,   KC_F,   KC_LBRC, KC_RBRC, KC_B,    KC_G, KC_T, KC_S, KC_SLSH, KC_RSFT,
        _______, _______, _______, _______, _______,
                                  _______, _______, _______, _______, _______
    ),
    // 数字・矢印・F キー。Esc の位置で BASE / 押し込みの位置で Eucalyn に切り替え（電源を切ると BASE に戻る）
    [_META] = LAYOUT(
        _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                       KC_6,    KC_7,    KC_8,  KC_9,    KC_0,    KC_PIPE,
        _______, XXXXXXX, XXXXXXX, KC_INT5, KC_INT4, KC_PLUS, KC_PLUS,  KC_UNDS, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_DOT,  KC_MINS,
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,    KC_F7,   KC_F8,   KC_F9,   KC_F10, KC_F11, KC_F12,  _______,
        DF(_BASE), DF(_ECLYN), _______, _______, _______,
                                  _______, _______, _______, KC_PSCR, QK_BOOT
    ),
    // 記号
    [_SYMB] = LAYOUT(
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,    KC_PERC,                    KC_CIRC, KC_AMPR, KC_ASTR, KC_GRV,  KC_TILD, KC_PIPE,
        _______, XXXXXXX, XXXXXXX, KC_GRV,  KC_TILD,   XXXXXXX, KC_LPRN,  KC_RPRN, KC_DQUO, KC_COLN, KC_MINS, KC_UNDS, KC_SLSH, KC_INT3,
        _______, XXXXXXX, KC_APP,  KC_LGUI, XXXXXXX,   XXXXXXX, KC_LBRC,  KC_RBRC, XXXXXXX, KC_QUOT, XXXXXXX, XXXXXXX, KC_QUES, _______,
        _______, _______, _______, _______, _______,
                                  _______, _______, _______, KC_HOME, KC_END
    ),
};

#if defined(ENCODER_MAP_ENABLE)
// 左: 音量 / 右: ページ送り。向きが逆なら keyboard.json の pin_a と pin_b を入れ替える
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGUP, KC_PGDN) },
    [_ECLYN] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGUP, KC_PGDN) },
    [_META]  = { ENCODER_CCW_CW(KC_LEFT, KC_RGHT), ENCODER_CCW_CW(KC_UP,   KC_DOWN) },
    [_SYMB]  = { ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(KC_HOME, KC_END)  },
};
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case META_GSP:
            // LT() のタップは修飾付きキーを送れないので、ここで Win+Space に差し替える
            if (record->tap.count && record->event.pressed) {
                tap_code16(G(KC_SPC));
                return false;
            }
            break;
    }
    return true;
}
