# KoyoriNano のテスト

## PC

リポジトリ直下に .build を作成し、C++17 で実行します。テストでは assert を使用するので NDEBUG を定義しないでください。

~~~sh
g++ -std=c++17 -O2 -pthread -Isrc tests/api.cpp src/KoyoriNano.cpp src/KoyoriVoice.cpp src/frontend/reading.cpp src/koyori.cpp -o .build/api
.build/api
g++ -std=c++17 -Itests/mocks -Isrc tests/stream.cpp -o .build/stream
.build/stream
~~~

api.cpp は標準設定と従来 API の波形一致、話速・ピッチ・音量、入力エラー、非同期処理中の再要求、停止、再開、出力側エラーを調べます。stream.cpp は M5 の再生完了まで元の PCM ポインタを保持するテスト用出力を使い、リングの複数周、端数、停止、書き込み失敗からの復帰を確認します。

voice.cpp は、音素ごとの長さの指定も調べます。既存の g2p.cpp、smoke.cpp、voice.cpp はそれぞれ api.cpp と同じソース構成でビルドできます。-DKOYORI_FIXED を付けると、ESP32-C3 用の整数演算の経路を PC で検査できます。ブラウザ版は [WASMの手順](../tools/web/README.md) も実行してください。

## ボード

[導入手順](../ARDUINO.md) に従い、PSRAM を無効にして各例をビルドします。Arduino CLI での例を示します。

~~~sh
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PartitionScheme=default_8MB,PSRAM=disabled --library . examples/04_SerialTTS
~~~

PlatformIO の atoms3r 環境も 04_SerialTTS を使用します。Atom S3R + Echo Base にこの例を書き込んだ後、シリアルモニターを閉じて python tests/atom.py COM3 を実行します。COM3 は実際のポートに置き換えてください。pyserial が必要です。スピーカーから音が出ます。

実機テストはシリアル応答、停止と復帰、上限超過、PSRAM と空きヒープを確認します。音響的な音質やアナログ出力、MAX98357A の動作は測定しません。

## 配布

python tools/package_arduino.py で .build/KoyoriNano-2.1.0.zip を作成します。展開先の KoyoriNano を --library に指定して examples/08_PCMCallback をビルドすれば、M5 ライブラリに依存しない経路を検査できます。
