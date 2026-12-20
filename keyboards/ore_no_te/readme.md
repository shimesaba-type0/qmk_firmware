# ore no te（俺の手 v1）

片手 4 段＋親指 4 キーの分割キーボード（片手 5×7 マトリクス、COL2ROW）。
Pro Micro（ATmega32U4 / caterina）、左右は TRRS のシリアル（D2）。USB をつないだ側が左手として動く。

* Keyboard Maintainer: [shimesaba-type0](https://github.com/shimesaba-type0)
* Hardware Supported: ore no te v1 PCB（このリポジトリのルートにある KiCad データ）, Pro Micro

ビルドと書き込み:

    qmk compile -kb ore_no_te -km default_jp
    qmk flash -kb ore_no_te -km default_jp

keymap は `default`（US 配列の OS 用）、`default_jp`（JIS 配列の OS 用）、`default_win_us`（左下が Win キー）の 3 つ。

ブートローダーに入るには、META か SYMB を押しながら右手いちばん外の上（`-` の位置）の QK_BOOT を押す。
Pro Micro の RST と GND を 2 回すばやくショートしてもよい。

## 2020 年版からの書き直し

元は、このリポジトリの `ore_no_te` ブランチ（2020-10-04 の ba076e8）にある `keyboards/ore_no_te`。そのブランチは当時のまま残してある。

### 当時と同じ動きにするために変えたところ

ピン（行 D4/C6/D7/E6/B4、列 F4/F5/F6/F7/B1/B3/B2）、マトリクス、シリアル D2、debounce 5ms、caterina、無効にしていた機能は元のまま。keymap は、当時の QMK が実際に作っていたキーコードと同じになるように、書き方だけを変えた。

* `LT()` は、当時も今も「タップ側は修飾なしの基本キー」「レイヤーは下位 4 ビット」しか使わない。そのため元の書き方は、見た目と実際の動きが違っていた。
  * 左親指いちばん外 `LT(_META, G(KC_SPC))` と、その隣 `LT(_SYMB, C(KC_SPC))` は、**タップしても Space だけ**（Win や Ctrl は付かない）。→ `LT(_META, KC_SPC)` / `LT(_SYMB, KC_SPC)` と書いた。
  * 右親指 `LT(SYMB, KC_DEL)` の `SYMB` は自作キーコード（当時の SAFE_RANGE+4 = 0x5CF4）で、下位 4 ビットが 4 = `_SYMB` なので、たまたま SYMB レイヤーになっていた。→ `LT(_SYMB, KC_DEL)`。
  * 右親指いちばん外 `LT(KC_RCTL, KC_RALT)` は、KC_RCTL（0xE4）の下位 4 ビットが 4 なので、押している間 SYMB、タップで右 Alt だった（右 Ctrl にはならない）。→ `LT(_SYMB, KC_RALT)`。
* 名前が変わったキー: `EEP_RST` → `EE_CLR`、`RESET` → `QK_BOOT`、`KC_MHEN`/`KC_HENK`/`KC_JYEN` → `KC_INT5`/`KC_INT4`/`KC_INT3`。
* META の上段で、レイヤー番号がそのままキーとして置かれていた所は、当時も何も起きなかったので `XXXXXXX` にした。
  * `default` / `default_win_us`: 左から 3 つ目の `_BASE`。4〜6 つ目の ARROW / ECLYN / BASE は自作キーコードなので、今までどおり「EEPROM に保存されるデフォルトレイヤー」を切り替える。
  * `default_jp`: 4・5 つ目の `_ARROW` / `_ECLYN`。**JIS 版では ARROW / ECLYN への切り替えは元から効いていなかった。** 6 つ目の BASE だけが効く。
* 使っていなかった空の `matrix_init_user` などと `persistent_default_layer_set` は消した。

親指の Win+Space や右 Ctrl を「本来やりたかった動き」に直すなら、`LT` ではなく別の書き方（tap dance や `process_record_user`）が要る。ここでは当時の手ざわりを戻すことを優先して、直していない。
