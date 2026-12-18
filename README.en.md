# Koyori-TTS Nano

A lightweight Japanese speech synthesis engine for microcontrollers. This release includes the [Tsukuyomi-chan voice model](models/nano/MODEL_CARD.md).

<!-- voice:start -->
## Koyori-TTS Nano の音声利用条件

Koyori-TTS Nano は音声合成エンジンです。配布している音声モデルは「つくよみちゃんモデル」、話者はつくよみちゃんです。本プロジェクトは非公式です。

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

Original code uses [Apache-2.0](LICENSE). Technical guides use [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). **Models, audio and bundles containing weights are excluded.** See [license scope](LICENSING.md).

[Technical reports in Japanese (PDF)](reports/README.md) · [Project website](https://koyori.yosbase.dev/) · [日本語](README.md)

The Tsukuyomi-chan model runs at 24 kHz. Large is the teacher. Only Nano and LF-DDSP are used for acoustic synthesis. The voice is Tsukuyomi-chan (CV Rei Yumesaki). Koyori is the software name.

The [Koyori Model License 1.0](models/LICENSE.md) permits commercial use, modification and redistribution subject to the upstream terms. Preserve the notices, require recipients to pass on the corpus terms, and prominently display the credit and voice rules to users, including before payment. Credit Koyori-TTS Nano, developer yossy and voice Tsukuyomi-chan when publishing works containing generated audio or selling products incorporating the software, model or audio. Use descriptions or manuals. Private use and in-person demonstrations need no output credit. No device marking is required. Redistribution rules still apply. Do not use outputs to criticize or attack people, advocate for or against political, religious or ideological positions, publish sensitive material without audience restrictions, or give others reusable voice material, including by supplying another synthesizer trained on outputs. Follow the software terms. Samples are for listening only. The Japanese terms below govern.

## Browser demo

Open [docs/index.html](docs/index.html) locally after cloning the repository. Keep the entire docs directory together. Choose a preset or enter a short Japanese sentence. The browser estimates readings for kanji. You can edit the reading in kana. Synthesis runs locally in WebAssembly and plays audio directly via Web Audio. The demo does not offer an audio download. The input limit is 64 characters and 64 phonemes.

## Microcontroller

Run `pio run -e atoms3r` from the repository root to build the seven-preset demo for ATOM S3R and Atomic Echo Base. Use `pio run -e tone` for a synthetic tone. See [board instructions](mcu/esp32s3/README.md). On AtomS3 Lite (ESP32-S3 at 240 MHz, no PSRAM), Nano with the Tsukuyomi-chan model and no PIE optimizations generated 50.32 seconds of audio in 22.13 seconds (RTF 0.4397, 2.27× real time). We ran seven presets three times after one warm-up round. The first PCM block arrived in 58.6–181.8 ms. These timings exclude text processing and playback. RP2350 support is pending.

[Core API](src/koyori.h) · [Examples](samples) · [Web build](tools/web/README.md) · [Tests](tests/README.md)

[Benchmarks](benchmarks/README.md) · [Contributing](CONTRIBUTING.md) · [Citation](CITATION.cff) · [Changelog](CHANGELOG.md)
