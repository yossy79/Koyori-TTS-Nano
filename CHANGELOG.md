# v2.1.0

Koyori の声のつながりと発音の長さを改善しました。Arduino 版とブラウザ版の両方で新しい音声モデルを使えます。

- 共通53文の評価で、有声の音素境界における声の高さの平均段差が 0.66 半音から 0.30 半音に減りました。
- 教師モデル Large との音素長の平均絶対誤差が 21.1 ms から 7.5 ms に減りました。
- 122,599 パラメータ、24 kHz 出力、対応ボード、公開 API は従来どおりです。読み変換や推論時の補正処理に変更はありません。

[評価方法](https://github.com/yossy79/Koyori-TTS-Nano/blob/v2.1.0/TECHNICAL.md)

# v2.0.3

- ESP32-C3 に対応。FPU がないため、読み推定・A34・Pulse DDSP を整数演算で行う経路を src/fixed に追加。
- 他の機種の合成処理、公開 API、音声モデルに変更はありません。

@kyoro さん、ESP32-C3 対応の [PR #3](https://github.com/yossy79/Koyori-TTS-Nano/pull/3) をありがとうございます！

# v2.0.2

- 初代 ESP32 に対応し、旧 M5Stack Atom Echo（Atom Voice）用の PlatformIO 環境 `atomecho` を追加。
- A34 の作業領域を入力上限の64音素に合わせ、静的 RAM を27,008バイト削減。公開 API と音声モデルは従来どおりです。

@ochisamu さんによる [PR #2](https://github.com/yossy79/Koyori-TTS-Nano/pull/2) では、PSRAM なしの旧 Atom Echo で内蔵スピーカーからの再生と停止・再開を確認しました。対応と実機検証に感謝します！

# v2.0.1

- ESP32-P4 に対応。M5Stack Tab5 用の PlatformIO 環境 tab5 を追加。
- 既存の API と音声モデルに変更はありません。

@kyoro さんによる [PR #1](https://github.com/yossy79/Koyori-TTS-Nano/pull/1) での実測では、Waveshare ESP32-P4-NANO（400 MHz）で実時間の4.36倍速、最初の128サンプルまで平均45.3 msでした。Tab5 はビルド確認のみで、実機動作は未確認です。移植と検証に感謝します！

# v2.0

- 標準話者をつくよみちゃんからKoyoriに変更。旧版の利用条件はそのまま維持。
- A34の量子化重みと音響推論、Pulse DDSP、G2P Nanoを統合。
- Voice は生の18次元特徴を使用。旧正規化済み入力には render を維持。
- 「こより」の平板アクセントを追加。手動の指定を優先。
- ブラウザ試聴版の合成処理をA34とG2P Nanoに更新。漢字の読み推定と修正機能を維持。
- Arduino ライブラリ KoyoriNano を追加。非同期再生、停止、話速・ピッチ・音量、M5・I2S・PCM 出力に対応。
