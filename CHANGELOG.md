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
