# Koyori-TTS 技術文書 v0.6

2026年12月17日　著者 yossy

| 文書 | 閲覧用 |
| --- | --- |
| Koyori-TTS 基礎研究報告 | [PDF](Koyori-TTS_Foundations_ja_v0.6.pdf) |
| Koyori-TTS Nano 技術報告書 | [PDF](Koyori-TTS-Nano_Technical_Report_ja_v0.6.pdf) |

## 配布版の利用条件

両報告書は研究時点の構成・測定記録です。現行版の音声付き作品の公開・製品販売では、[音声利用条件](../NOTICE.md)に従い、Koyori-TTS Nano、開発者 yossy、話者つくよみちゃんを表示してください。モデルの組み込み・配布には[モデル配布条件](../models/LICENSE.md)も適用されます。

## 読む順序

- 声を数値で表す考え方から知りたい場合は、基礎研究報告の第3〜5章と付録（19〜20ページ）を参照してください。
- 現行版の蒸留経路は Nano 報告の図3（12ページ）、学習条件と評価は付録B（26〜27ページ）にあります。PC の C++ 推論で116文を合成し、固定の認識器で21誤り / 3,912音素でした。聞き手の自然さの評価とは区別しています。
- つくよみちゃんモデルの性能は [AtomS3 Lite と PC の測定結果](../benchmarks/README.md) を参照してください。報告書内の数値は研究時点の記録です。

## 研究資料と利用条件

初期研究には [JSUT BASIC5000](https://sites.google.com/site/shinnosuketakamichi/publication/jsut) を使用しました。Sonobe, Takamichi & Saruwatari (2017), [JSUT corpus](https://arxiv.org/abs/1711.00354) を基礎研究報告［7］、Nano 報告［3］で引用しています。現行の音響学習には tiny-voca-ja の合成音声とつくよみちゃんコーパス Vol.1 を用いました。[出典一覧](../THIRD_PARTY_NOTICES.md)

報告書の自作部分は [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) です。音声とモデルには[別の利用条件](../models/LICENSE.md)が適用されます。
