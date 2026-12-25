# Koyori-TTS Nano v2.0.1

ESP32・ESP32-S3・ESP32-P4とPCで動く日本語音声合成エンジンです。話者は **Koyori**（合成音声）。サンプリング周波数は24 kHz、出力は16ビットモノラルです。

[English](README.en.md) · [Arduino 導入手順](ARDUINO.md) · [実測結果](TECHNICAL.md) · [変更履歴](CHANGELOG.md)

| 環境 | 入力 | 出力 |
|---|---|---|
| Arduino / ESP32・ESP32-S3・ESP32-P4 | かな・カナ・英数字・対応記号 | M5Unified、標準 I2S、PCM コールバック |
| ブラウザ | 上記に加えて漢字の読みを推定 | 端末内で合成・再生 |

Atom S3R（240 MHz）で読み変換込み **2.58倍速**。PSRAM 無効、ネット接続不要。64音素までの短文を対象にしています。再生バッファは 6 KiB で、合成全体のメモリ使用量は[測定条件](TECHNICAL.md)をご覧ください。

## 利用条件

[配布物ごとの条件](LICENSING.md)をご確認ください。自作コードはApache-2.0です。重みを含むヘッダーと組み込み製品のモデル部分には [Koyori Model License 2.0](LICENSE-model.md) と [Koyori Voice Terms 1.0](speakers/koyori/NOTICE.md) が適用されます。

生成音声は動画やゲームなど完成作品に利用でき、収益化も可能です。音声のクレジットは任意です。表記例は「音声合成：Koyori-TTS Nano（Koyori）」です。再利用用の音声素材の配布や、生成音声を介して第三者に声質を再提供することは禁止されています。

機器やサービスで提供する際は話者と音声利用条件を利用者に示してください。再配布時は規約、権利表示、[第三者の表示](THIRD_PARTY_NOTICES.md)と必要な本文を添え、変更内容を示してください。

## ブラウザで試す

ブラウザ版の ZIP を展開して [index.html](docs/index.html) を開き、「合成して再生」を押してください。ブラウザ版は漢字の読みも推定します。入力文と生成音声は端末内で処理します。[ビルドとテスト](tools/web/README.md)

## Arduino IDE / PlatformIO

[Arduino ライブラリの導入と API](ARDUINO.md) ｜ [8つのスケッチ例](examples/)

Atom S3R と Echo Base は PSRAM なしでストリーミング再生できます。M5Unified と M5GFX をインストールしてお使いください。

~~~cpp
#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (speaker.begin() && voice.begin(speaker))
    voice.say("こんにちは、こよりです。");
}
void loop() { delay(10); }
~~~

Arduino IDE ではリリース添付の KoyoriNano-2.0.1.zip を使用します。ソースから ZIP を作るには Python 3 で `python tools/package_arduino.py` を実行してください。

### シリアル入力デモ

Atom S3RにEcho Baseを接続し、PlatformIOでビルドします。

    pio run -e atoms3r

旧 [Atom Echo（Atom Voice）](https://docs.m5stack.com/en/atom/Atom_Voice) では `pio run -e atomecho -t upload` で書き込みます。内蔵スピーカーを使うので Echo Base は不要です。正面ボタンを押すと「こんにちは、こよりです。」と発声し、再生中に押すと停止します。

M5Stack Tab5（ESP32-P4）では `pio run -e tab5` を使います。

試験アプリはUSBシリアルでUTF-8の文を改行区切りで受け付けます。115200 bpsで「こんにちは、こよりです。」を送ってください。再生中に ! を1行送ると停止します。

[かな・英数字入力とアクセント指定、PCテスト](G2P-Nano.md) ｜ [モデルカード](speakers/koyori/MODEL_CARD.md)

## 旧版を使っている方へ

v2では話者と利用条件が変わります。従来の声を使い続ける場合は[旧版の固定コミット](https://github.com/yossy79/Koyori-TTS-Nano/tree/8a4187460788a8895f49bb65d90e71ff48acf072)を指定してください。旧版の許諾は変わりません。ブラウザ版も話者 Koyori に変更しました。
