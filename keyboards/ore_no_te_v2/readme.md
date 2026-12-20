# ore no te v2（俺の手 v2）

25 キー＋EC12 ロータリーエンコーダー 1 個の分割キーボード（片手 4×7 マトリクス、COL2ROW）。
左右は同じ基板を裏返して使う。Pro Micro（ATmega32U4 / caterina）、左右は TRRS のシリアル（D2）。

* Keyboard Maintainer: [shimesaba-type0](https://github.com/shimesaba-type0)
* Hardware Supported: ore no te v2 PCB, Pro Micro

ビルド:

    qmk compile -kb ore_no_te_v2 -km default

書き込み（左右それぞれ、USB をつないだ側に書く）:

    qmk flash -kb ore_no_te_v2 -km default

## ブートローダーに入る方法

* 基板のリセットスイッチを押す（8 秒ほど書き込み待ちになる。入らなければ 2 回すばやく押す）
* Tab（右手は \ の位置）を押しながら USB を挿す（Bootmagic）
* META レイヤーの右手いちばん外の上（`-` の位置）の QK_BOOT

## メモ

* USB をつないだ側が「左手」として動く（MASTER_LEFT）。USB は左手に挿す。
* 右手のエンコーダーは基板が裏返しなので、A/B を入れ替えて回転の向きをそろえている。
  向きが逆なら `keyboard.json` の `pin_a` / `pin_b` を入れ替える（左は `encoder.rotary`、右は `split.encoder.right.rotary`）。
