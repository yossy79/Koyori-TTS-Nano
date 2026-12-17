# Koyori-TTS Nano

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

Original code uses [Apache-2.0](LICENSE). Technical guides use [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). **Models, audio and bundles containing weights are excluded.** See [license scope](LICENSING.md).

[Technical reports in Japanese (PDF)](reports/README.md) · [Project website](https://koyori.yosbase.dev/) · [日本語](README.md)

[Nano F2](models/nano/MODEL_CARD.md) runs at 24 kHz. Large is the teacher. Only Nano and LF-DDSP are used for acoustic synthesis. The voice is Tsukuyomi-chan (CV Rei Yumesaki). Koyori is the software name.

The [Koyori Model License 1.0](models/LICENSE.md) permits commercial use, modification and redistribution subject to the upstream terms. Preserve the notices, require recipients to pass on the corpus terms, and prominently display the credit and voice rules to users, including before payment. Attribution is optional for finished works using only the generated voice. Do not use outputs to criticize or attack people, advocate for or against political, religious or ideological positions, publish sensitive material without audience restrictions, or give others reusable voice material, including by supplying another synthesizer trained on outputs. Follow the software terms. Samples are for listening only. The Japanese terms below govern.

## Browser demo

Open [docs/index.html](docs/index.html) locally after cloning the repository. Keep the entire docs directory together. Choose a preset or enter a short Japanese sentence. The browser estimates readings for kanji. You can edit the reading in kana. Synthesis runs locally in WebAssembly and produces downloadable mono PCM WAV files. The input limit is 64 characters and 64 phonemes.

## Microcontroller

Run `pio run -e atoms3r` from the repository root to build the seven-preset demo for ATOM S3R and Atomic Echo Base. Use `pio run -e tone` for a synthetic tone. See [board instructions](mcu/esp32s3/README.md). The measured real-time factor was 0.4062 on the earlier ATOM S3R benchmark with the previous model, excluding text processing and playback. RP2350 support is pending.

[Core API](src/koyori.h) · [Examples](samples) · [Web build](tools/web/README.md) · [Tests](tests/README.md)

[Benchmarks](benchmarks/README.md) · [Contributing](CONTRIBUTING.md) · [Citation](CITATION.cff) · [Changelog](CHANGELOG.md)
