# ATOM S3R + Atomic Echo Base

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

以上は[公式テンプレート（クレジット任意版）](https://tyc.rei-yumesaki.net/wp-content/uploads/tsukuyomi-chan_credit_template2.html)の使用素材と製品名を本ソフトに合わせたものです。商用利用にも上記の禁止事項が適用されます。試聴用 WAV は音声素材として提供していません。モデルの配布条件は [Koyori Model License 1.0](../../models/LICENSE.md) を参照してください。
<!-- voice:end -->

音声デモは起動時に USB シリアル（115200 bps）へ利用条件を表示します。再表示には atoms3r で `?`、serial_echo で `/terms` と改行を送ります。単体製品へ組み込む場合はシリアル接続の有無にかかわらず、初回利用前に必ず読める画面や同梱の案内に上記の文面を掲載してください。

[デモ](examples/AtomS3R/main.cpp) · [音声出力](library/speaker.h) · [共通API](../../src/koyori.h)

## テスト音を鳴らす

### 1. 機材とソフトを用意する

- M5Stack ATOM S3R
- Atomic Echo Base
- データ通信に対応した USB-C ケーブル
- [Git](https://git-scm.com/downloads) と [PlatformIO](https://platformio.org/install) をインストールした PC

ATOM S3R を Atomic Echo Base に取り付け、USB ケーブルで PC に接続します。

### 2. プロジェクトを取得する

ターミナルで次のコマンドを実行します。

~~~sh
git clone https://github.com/yossy79/Koyori-TTS-Nano.git
cd Koyori-TTS-Nano
~~~

VS Code の PlatformIO 拡張機能を使う場合は、取得した `Koyori-TTS-Nano` フォルダーを開き、以降のコマンドを PlatformIO のターミナルで実行してください。

### 3. 書き込んで再生する

書き込むと、ATOM S3R に入っているファームウェアが置き換わります。

~~~sh
pio run -e tone -t upload
~~~

画面に **TEST TONE** と表示されたら、本体のボタンを短く押します。約0.5秒の音が4回鳴れば成功です。長押ししてからもう一度短く押すと、1回だけ鳴ります。

## 日本語を読み上げる

リポジトリ直下で操作します。音響モデルとLFテーブルは models/nano にあり、コンパイル時に組み込まれます。

次のコマンドで日本語デモを書き込みます。

~~~sh
pio run -e atoms3r -t upload
~~~

画面に **NANO / AUTO** と表示されたら、ボタンを短く押します。約0.65秒後に合成が始まり、1〜4番の文を続けて読み上げます。

| 操作 | 動作 |
| --- | --- |
| 短押し | 選択中の文を再生。もう一度押すと同じ文を再生 |
| 待機中に長押し | AUTO → 1 → 2 → … → 7 → AUTO の順に切り替え |

### デモの例文

1. 聞こえますか？
2. こんにちは、こよりです。
3. この声は、今、この小さなマイコンで作っています。
4. まだまだ、開発中です。
5. 手のひらサイズの、音声合成です。
6. 今日は、どんな音が聞こえるかな？
7. 一緒にロボットを組み立ててみませんか。

<details>
<summary>PC からシリアル通信で操作する</summary>

次のコマンドでシリアルモニターを開きます。

~~~sh
pio device monitor -b 115200
~~~

`0` で AUTO、`1`〜`7` で例文を選び、`p` で再生します。たとえば `2p` を送ると「こんにちは、こよりです。」と読み上げます。

</details>
