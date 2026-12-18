# Koyori-TTS Nano

手のひらサイズのマイコンで、日本語の声を作る音声合成エンジンです。現在の音響モデルは [Nano F2](models/nano/MODEL_CARD.md) です。[測定条件を見る](#合成速度)

[公式サイト](https://koyori.yosbase.dev/) · [English](README.en.md) · [ブラウザで試す](#ブラウザで試す) · [実機で試す](#atom-s3r-で試す) · [声ができる仕組み](#声ができる仕組み)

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

個人利用、研究・実験、電子工作への組み込み、展示・実演だけの場合、生成音声のクレジットは不要です。機器本体への印刷も不要です。

生成音声を含む動画・音声作品などを公開する場合（実演動画やSNS投稿を含む）は、概要欄・投稿本文・作品内など、視聴者が確認できる場所にソフト名・開発者名・話者名を記載してください。音声のない写真や記事は対象外です。

本ソフト・モデルまたは生成音声を組み込んだ製品を販売する場合は、説明書・電子マニュアルなど購入者が確認できる場所に同じ情報を記載してください。ソフト・モデルを同梱する場合は、無償配布でも別途、再配布条件に従い、利用者が必ず目にする場所に利用条件と権利表示を掲載してください。有料提供時は支払い前にも掲載してください。

表記例　音声合成：Koyori-TTS Nano（開発：yossy）／話者：つくよみちゃん

短縮例　音声：Koyori-TTS Nano / yossy（つくよみちゃん）

音声だけでなく、つくよみちゃんのキャラクターデザインや商標をご利用になりたい場合は、つくよみちゃんキャラクターライセンスに従ってクレジット表記をお願いいたします。

https://tyc.rei-yumesaki.net/about/terms/

【商用利用について】

個人・法人問わず、商用利用に制限はありません。

以上は[公式テンプレート（クレジット必須版）](https://tyc.rei-yumesaki.net/wp-content/uploads/tsukuyomi-chan_credit_template1.html)をもとに、本ソフト独自の用途別表記条件を加えています。商用利用にも上記の禁止事項が適用されます。試聴用 WAV は音声素材として提供していません。モデルの配布条件は [Koyori Model License 1.0](models/LICENSE.md) を参照してください。
<!-- voice:end -->

[Large から Nano への蒸留と評価](TECHNICAL.md) · [出典](THIRD_PARTY_NOTICES.md)

## 技術報告書 v0.6

| 文書 | 内容 |
| --- | --- |
| [Koyori-TTS 基礎研究報告（PDF・20ページ）](reports/Koyori-TTS_Foundations_ja_v0.6.pdf) | 音響軌道と LF-DDSP の仕組み、初期実験、Large の学習と検証 |
| [Nano 技術報告書（PDF・27ページ）](reports/Koyori-TTS-Nano_Technical_Report_ja_v0.6.pdf) | F2 の蒸留経路、組み込み実装、116文の音素認識評価 |

[各報告書の読み方と研究資料](reports/README.md)

## サンプル音声

試聴専用です。素材としての再配布・販売はできません。ブラウザ版で合成した音声です（WAV・24 kHz・16ビット・モノラル）。

- [こんにちは、オンセーゴーセーのデモです。](samples/greeting.wav)
- [今日は、どんな音が聞こえるかな？](samples/question.wav)
- [一緒にロボットを組み立ててみませんか。](samples/robot.wav)

## デモの試し方

| やりたいこと | 使うもの | 読み上げられる文 |
| --- | --- | --- |
| 自分の文章を音声にして保存する | ブラウザ | 自由入力・例文7つ |
| マイコンで合成してスピーカーから鳴らす | ATOM S3R ＋ Atomic Echo Base | 例文7つ |

どちらも同じ音響モデル（Nano F2 / Fw_2500）と発声器を使います。ブラウザでは例文も自由入力と同じように再生のたびに読みとアクセントを推定するため、実機の固定例文とは抑揚が異なる場合があります。

### ブラウザで試す

1. リポジトリをダウンロードします。ZIP で取得した場合は、フォルダごと展開します。
2. 手元の [`docs/index.html`](docs/index.html) をブラウザで開きます。`docs/assets` も必要です。GitHub のファイル表示画面では実行できません。
3. 例文を選ぶか、好きな文章を入力して **「合成して再生」** を押します。Ctrl + Enter（Mac では ⌘ + Enter）でも再生できます。

自由入力では、端末内で漢字の読みとアクセントを推定します。入力内容は外部に送信されません。

- **読みが違うとき**は、「読みを修正」で正しい読みをかなで入力してください。
- **長すぎるとき**は、句読点の位置で文を分けてください。上限は入力時に64文字、変換後に64音素です。「か」は1文字ですが、音素は /k/ と /a/ の2つです。

### ATOM S3R で試す

ATOM S3R に Atomic Echo Base を取り付け、データ通信対応の USB-C ケーブルで PC に接続します。PC には Git と PlatformIO が必要です。

**[実機ガイドを開く](mcu/esp32s3/README.md)** — プロジェクトの取得から、テスト音の確認、日本語デモの書き込み、ボタン操作まで順に説明しています。

日本語デモを書き込んで画面に `NANO / AUTO` と表示されたら、ボタンを短く押します。最初の4文を続けて読み上げます。待機中に長押しすると、例文を1つずつ選べます。

<details>
<summary>PlatformIO でビルドだけ行う場合</summary>

リポジトリ直下で実行します。これらのコマンドでは実機に書き込みません。

~~~sh
pio run -e tone
pio run -e atoms3r
~~~

</details>

[USB シリアルで自由文を合成するデモと C++ API](SERIAL.md) は serial_echo 環境で使用できます。漢字はかなで入力してください。RP2350 は未対応です。

## 合成速度

**Nano F2 は AtomS3 Lite で実時間の約2.27倍速**で合成できました。ESP32-S3（240 MHz、PSRAM なし）で、PIE 最適化を使わずに内蔵7例文を1周した後、3周分を測定しました。

| 指標 | 測定値 |
| --- | ---: |
| 1秒分の音声を作る時間 | 約0.44秒 |
| 再生速度に対する合成速度 | 約2.27倍 |
| RTF（合成時間の合計 ÷ 音声の長さの合計） | 0.4397 |
| 最初の PCM ブロックまで | 58.6〜181.8 ms |
| 模擬再生時の合成コアの平均負荷（推定） | 42.3% |
| 計測ファーム全体の静的 RAM | 89.1 KiB |

21回の合成で50.32秒分の音声を22.13秒で生成しました。CPU 負荷は別途、24 kHz の再生に合わせて待機を入れたときの推定値です。

計測区間は変換済みの音素データから波形を作るまでです。読みの推定、再生、ボタンを押してから音が出るまでの待ち時間は含みません。

ブラウザの画面に表示される合成時間は、そのブラウザでの実測値です。

[実機の測定条件](benchmarks/README.md) · [PC での測定結果](benchmarks/nano-pc.md)

## 声ができる仕組み

Nano は、AI が予測した声の高さや響きをもとに、デジタル信号処理で声の波形を作ります。

![音素の特徴量を音響モデルに入力し、LF-DDSP で音声波形を作る流れ](images/architecture.svg)

1. **話し方を予測する**
   [音響モデル](src/acoustic/inference.h) が前後の音素を手がかりに、音の長さや、声の高さ・強さ・響きの変化を予測します。
2. **音の変化をつなぐ**
   AI が予測するのは、1つの音素につき始まりから終わりまでの5地点の値です。その間を計算で補うことで、AI の計算量を抑えながら約5.3ミリ秒（128サンプル）ごとに声を調整します。
3. **波形を作る**
   [発声器（LF-DDSP）](src/ddsp/dsp.h) が声帯の振動を模した音と息のような雑音を混ぜ、口や喉の響きを再現するフィルターをかけます。実機では[再生処理](mcu/esp32s3/library/speaker.h)が波形を順次スピーカーに送ります。

[モデルの詳細](models/nano/MODEL_CARD.md) · [ブラウザ版の実装とテスト（WebAssembly・実数 FFT）](tools/web/README.md)

## 組み込み用 API

2番目の例文「こんにちは、オンセーゴーセーのデモです。」を合成する例です。`example()` の番号は 0 から始まります。

~~~cpp
#include "koyori.h"

bool output(const int16_t* samples, int count);

bool greet() {
    return koyori::render(koyori::example(1), output);
}
~~~

`output` は、音声を受け取るために利用側で実装する関数です。[ATOM S3R の実装例](mcu/esp32s3/examples/AtomS3R/main.cpp)も参照してください。

- [`render()`](src/koyori.h) は同期的に動作し、24 kHz・16ビット・モノラルの PCM を分割して `output` に渡します。並列には呼び出せません。
- `samples` が有効なのはコールバックの実行中だけです。後で使う場合はコピーしてください。
- `output` が `false` を返すと合成を中止します。

<details>
<summary>リポジトリ構成</summary>

| 場所 | 内容 |
|---|---|
| [src](src) | 読み・アクセント推定、音響モデル、LF-DDSP、PCM変換 |
| [mcu](mcu) | ボード固有の処理とサンプルファーム |
| [models](models) | 音響モデル、音源テーブル、読み推定器 |
| [samples](samples) | ブラウザ版の出力例 |
| [docs](docs) | ローカルで動作するデモ |
| [images](images) | 説明図 |
| [tools](tools/web/README.md) | WebAssembly のビルドとデモ生成 |
| [tests](tests/README.md) | PC とブラウザの回帰テスト |

</details>

## ライセンスとクレジット

自作コードは [Apache-2.0](LICENSE)、技術解説は [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) です。**モデル・音声・モデル内蔵デモには別の条件が適用されます。** [ライセンスの適用範囲](LICENSING.md)をご確認ください。

Nano F2 の音響モデルには [tiny-voca-ja dataset, gachimoto](https://huggingface.co/datasets/gachimoto/tiny-voca-ja) の合成音声と「つくよみちゃんコーパス Vol.1」（CV. 夢前黎、© 夢前黎）を使用しました。Koyori-TTS Nano は非公式のプロジェクトです。[台本・音声の出典](THIRD_PARTY_NOTICES.md)

[Benchmarks](benchmarks/README.md) · [Contributing](CONTRIBUTING.md) · [Citation](CITATION.cff) · [Changelog](CHANGELOG.md)
