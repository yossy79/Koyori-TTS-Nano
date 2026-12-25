# KoyoriNano 2.0.1

ESP32・ESP32-S3・ESP32-P4 向けの日本語音声合成ライブラリです。話者は合成音声 Koyori です。利用前に [音声利用条件](speakers/koyori/NOTICE.md) と [モデル規約](LICENSE-model.md) を確認してください。組み込み製品でも話者と利用条件を利用者に示してください。

## Arduino IDE

1. ボードマネージャーで Espressif Systems の esp32 を導入します。検証版は 3.3.7 です。
2. 「スケッチ」→「ライブラリをインクルード」→「.ZIP形式のライブラリをインストール」で KoyoriNano-2.0.1.zip を選択します。
3. M5 機器ではライブラリマネージャーから M5Unified と M5GFX を追加します。検証版はともに 0.3.0 です。I2S と PCM の例には不要です。
4. Atom S3R と Echo Base を接続し、ESP32S3 Dev Module、Flash Size 8MB、USB CDC On Boot Enabled、PSRAM Disabled を選びます。
5. 「ファイル」→「スケッチ例」→「KoyoriNano」から 01_HelloKoyori を開きます。書き込むと起動時に一回再生します。

~~~cpp
#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (!speaker.begin() || !voice.begin(speaker)) return;
  voice.say("こんにちは、こよりです。");
}
void loop() { delay(10); }
~~~

## PlatformIO

このリポジトリでは pio run -e atoms3r で 04_SerialTTS をビルドします。M5Stack Tab5（ESP32-P4）では pio run -e tab5 を使います。別プロジェクトに組み込む場合は ZIP の KoyoriNano フォルダを lib/ に展開してください。M5 利用時は M5Unified と M5GFX を lib_deps に指定します。ESP32 Arduino Core 3.x と C++17 以降が必要です。

## 旧 Atom Echo（Atom Voice、ESP32-PICO-D4）

[Atom Voice](https://docs.m5stack.com/en/atom/Atom_Voice) の内蔵スピーカーを標準 I2S（BCLK 19、WS 33、DOUT 22）で使います。Echo Base、M5Unified、M5GFX は不要です。音声用の GPIO 19、22、23、33 に外部機器を接続しないでください。

- PlatformIO では `pio run -e atomecho -t upload` で 04_SerialTTS を書き込みます。複数の機器がある場合は `--upload-port COM5` のように対象ポートを指定します。
- Arduino IDE ではこのソースから `python tools/package_arduino.py` で作った ZIP を導入し、ESP32 Dev Module（Flash 4 MB、PSRAM Disabled）を選択します。04_SerialTTS の冒頭の `#define KOYORI_ATOM_ECHO` を有効にして書き込みます。

正面ボタンを押すと挨拶を再生し、再生中に押すと停止します。シリアルからも文章を送れます。音量は `voice.setVolume(20)` で調整できます。

LED は待機中に緑、合成・再生中に青く光ります。赤く光った場合は初期化に失敗しています。

## スケッチ例

| 例 | 内容 |
|---|---|
| 01_HelloKoyori | 起動時に挨拶 |
| 02_AtomEchoBase | ボタンを押して読み上げ |
| 03_I2SSpeaker | MAX98357A 向け標準 I2S。BCLK、WS、DOUT は例の GPIO 4、5、6 から使用ボードに合わせて変更 |
| 04_SerialTTS | USB シリアル、115200 bps、UTF-8、LF 終端。? で状態、! で停止、TERMS で話者規約を表示。START の後に DONE または ERR を待つ |
| 05_AsyncSpeech | 非同期再生とボタンによる停止 |
| 06_AccentControl | {あめが:1} と {あめが:2} の比較 |
| 07_VoiceControl | 話速・ピッチ・音量と Arduino String |
| 08_PCMCallback | スピーカーなしでサンプル数とピークを集計 |

## API

| 呼び出し | 動作 |
|---|---|
| begin(output) | 出力先を参照で登録。先に機器側の begin を呼ぶ |
| say(text) | 読み推定から出力終了まで待つ。成功時 true |
| sayAsync(text) | 入力をコピーして開始。true は受付成功。キューはなく動作中の再要求は false |
| isSpeaking() / wait() | 処理中か確認 / 完了を待って結果を取得 |
| stop() | 停止を要求。停止完了は wait() で確認。停止時の結果は false |
| prepare(text) / play() | 読みを保存 / 保存した特徴から合成。再生ごとに PCM を生成 |
| setSpeed(0.5〜2.0) | 話速倍率。音素のフレーム数を変更。標準 1 |
| setPitch(0.5〜2.0) | 基本周波数の倍率。標準 1 |
| setVolume(0〜100) | PCM の振幅を設定。標準 100。M5 の機器音量は別に 60/255 で初期化 |
| error() / kana() / phones() / accent() / phoneCount() | 完了後のエラー、読み、音素列、アクセント、音素数 |

入力はかな・カナ・英数字・対応記号。無音込みで64音素まで。長文は句点などで分けてください。漢字は事前にかなに変換します。詳細は [G2P Nano](G2P-Nano.md) を参照してください。

出力先と voice はグローバルにこの順で置きます。出力先は voice より長く保持します。操作は一つのタスクから行い、同時合成は全インスタンス合計で1件です。低レベルの koyori::render や Voice と並行実行しないでください。処理中の設定変更は受け付けません。文字列の戻り値は次の操作前にコピーしてください。

## 出力とメモリ

M5 の begin() は Echo Base を初期化し、チャンネル0を専有します。既に M5.begin() を済ませた環境では speaker.begin(false) で機器初期化を省けます。PCM バッファは 1,024 サンプル × 3 面で 6,144 バイトです。I2S は 24 kHz、16 bit、左右同一出力です。

独自出力は bool callback(const int16_t* pcm, int samples) を begin に渡します。128 サンプルずつ 24 kHz モノラルで届きます。バッファは呼び出し内のみ有効です。必要に応じてコピーしてください。false で中断します。コールバックから wait() や同期合成を呼ばないでください。ブロックしている間は停止も待たされます。

ESP32 では合成時に 16 KiB スタックのタスクを作成します。読み推定に別途ヒープが必要です。M5 の再生例は全文 PCM を確保しません。設定や他のタスクの負荷により音切れが起きる場合があります。
