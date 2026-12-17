# Nano F2 / Fw_2500 自由文デモ

<!-- voice:start -->
## Koyori-TTS Nano の音声利用条件

Koyori はソフトウェア名で、話者はつくよみちゃんです。非公式のプロジェクトです。別の合成音声 F2 で事前学習した Large をつくよみちゃんの録音100文で話者適応し、Nano に蒸留しました。

本ソフトウェアの音声合成には、フリー素材キャラクター「つくよみちゃん」（© Rei Yumesaki）が無料公開している音声データを使用しています。

■つくよみちゃんコーパス（CV.夢前黎）

https://tyc.rei-yumesaki.net/material/corpus/

【禁止事項】

出力した音声を次の目的で使用することを禁止します。

■人を批判・攻撃すること。（「批判・攻撃」の定義は、つくよみちゃんキャラクターライセンス https://tyc.rei-yumesaki.net/about/terms/#condition3 に準じます）

■特定の政治的立場・宗教・思想への賛同または反対を呼びかけること。

■刺激の強い表現をゾーニングなしで公開すること。

■他者に対して二次利用を許可する形で公開すること。（出力した音声を素材として配布・販売する、出力した音声を用いて新たな音声合成ソフト類を作り他者に使用させるなど、つくよみちゃん（CV.夢前黎）の声質を他者が利用できるようにする行為全般を含みます）

■Koyori-TTS Nano本体の利用規約に違反すること。

【クレジット表記について】

Koyori-TTS Nano本体と、Koyori-TTS Nanoに付属するつくよみちゃんの話者モデルについては、クレジット表記を行っていただくかどうかは任意です。

▼記載していただける場合の例▼

Koyori-TTS Nano:つくよみちゃん

音声だけでなく、つくよみちゃんのキャラクターデザインや商標をご利用になりたい場合は、つくよみちゃんキャラクターライセンスに従ってクレジット表記をお願いいたします。

https://tyc.rei-yumesaki.net/about/terms/

【商用利用について】

個人・法人問わず、商用利用に制限はありません。

以上は[公式テンプレート（クレジット任意版）](https://tyc.rei-yumesaki.net/wp-content/uploads/tsukuyomi-chan_credit_template2.html)の使用素材と製品名を本ソフトに合わせたものです。商用利用にも上記の禁止事項が適用されます。試聴用 WAV は音声素材として提供していません。モデルの配布条件は [Koyori Model License 1.0](models/LICENSE.md) を参照してください。
<!-- voice:end -->

ATOM S3R と Atomic Echo Base を使用します。USB は UTF-8 の文字列と応答だけを運びます。読み変換、アクセント予測、音響推論、LF-DDSP と 24 kHz モノラル出力は S3R 側で行います。起動時に条件をシリアルへ出力します。/terms で再表示できます。重みの扱いは NOTICE.md と models/LICENSE.md を参照してください。

## ビルドと書き込み

~~~sh
pio run -e serial_echo
pio device list
pio run -e serial_echo -t upload --upload-port COM3
~~~

COM3 は例です。書き込みは本体の既存ファームウェアを置き換えます。元の tone と atoms3r 環境も残しています。起動後に本体ボタンを短押しすると「こんにちは、こよりです。」を合成します。

## シリアル

115200 bps、UTF-8、LF または CRLF。1行ずつ送り、OK または ERR が返ってから次を送ります。

~~~text
/info
p {あめが:1}ふる。
t {あめが:2}ふる。
ESP32は3.3Vです。
Hello World!
~~~

/info は状態、p は読みの確認のみ、t または接頭辞なしは発話です。先頭が p と空白で始まる英文は t を付けてください。KANA は展開後の読み、ACCENT は核直後に ↓、句境界に | を付けた表示、PHONES は補正後の音素です。gaps は再生キューが空だった回数の目安、read_us は読み変換時間、submit_us は出力待ちも含む最終ブロック投入までの時間です。

漢字を含む場合はかなに直してください。かな、英字辞書と綴り読み、数値、単位、一部記号に対応します。アクセントは {読み:核の位置} で1拍目から指定します。0 は末尾核、auto は範囲だけ固定します。句読点は括弧の外に置いてください。1行の本文は1024バイト以内、休止込み64音素以内です。長い場合は文を分割します。

Python から送る場合はシリアルモニターを閉じて実行します。

~~~sh
python -m pip install pyserial
python tools/serial_say.py COM3 /info
python tools/serial_say.py COM3 /terms
python tools/serial_say.py COM3 "こんにちは、こよりです。" --preview
python tools/serial_say.py COM3 "ESP32は3.3Vです。"
~~~

## C++ ライブラリ

python tools/package_voice.py で .build/KoyoriNano.zip を作成します。PlatformIO の場合は lib/KoyoriNano/src となるように展開します。C++17 以上を使用します。ESP32-S3 の高速 FFT には本リポジトリの platformio.ini と同じ Arduino 環境、-DKOYORI_ESP_DSP、32 KiB のループスタックを使用してください。通常の PC ビルドでは汎用 FFT を使います。

~~~cpp
#include <KoyoriVoice.h>
static koyori::Voice voice;
bool output(const int16_t* pcm, int samples); // 出力先で実装

bool speak() {
    return voice.say("こんにちは！", output);
}
~~~

output は 24 kHz、符号付き16ビット、モノラルを最大256サンプルずつ受け取ります。呼び出し中に消費またはコピーし、継続なら true、中断なら false を返します。say は最後の PCM を渡すまで同期実行します。再生待ちや端数バッファの送信は利用側で行います。出力機器の設定例は mcu/esp32s3/examples/SerialEcho/main.cpp にあります。

prepare(text) で解析し、kana()、phones()、accent()、phoneCount() で確認後に play(output) で再生できます。失敗時は error() を参照してください。Voice は静的領域に置き、全インスタンスを通じて一度に1呼び出しだけ実行します。音声出力コールバックから合成を再帰呼び出ししないでください。

## PC テスト

.build を作成してから実行します。モックはシリアルの行処理と PCM の受け渡しを確認します。実機の再生タイミングは対象外です。

~~~sh
g++ -std=c++17 -O2 -Isrc tests/voice.cpp src/KoyoriVoice.cpp src/frontend/reading.cpp src/koyori.cpp -o .build/voice
.build/voice
g++ -std=c++17 -O2 -Isrc -Itests/serial_mock tests/serial_mock/test.cpp src/KoyoriVoice.cpp src/frontend/reading.cpp src/koyori.cpp -o .build/mock
.build/mock
~~~
