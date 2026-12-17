# ATOM S3R の合成速度

旧モデルの測定では日本語6文を各2回合成し、合成時間の合計を音声長の合計で割った RTF は **0.4062** でした。入力は変換済み音素です。読み推定、再生、ボタン操作からの待ち時間は含みません。

現在の7例文デモの再測定値ではありません。比較時はボード、ビルド設定、コミット、モデル、入力文、試行数、計測区間、各試行の音声長と処理時間を併記してください。

## Nano の PC 測定

発表名は Nano、この測定の対象は旧版 Nano Fw_2500 です。[測定結果](nano-pc.md) と [各試行の時間](nano-pc.csv) を参照してください。

リポジトリ直下で .build を作成し、Windows で次のコマンドを実行します。

~~~sh
g++ -std=c++17 -O3 benchmarks/host.cpp src/koyori.cpp -o .build/host.exe
python benchmarks/peak_windows.py .build/timing.csv
python benchmarks/summary.py .build/timing.csv
~~~

ほかの OS では host を直接実行して標準出力を CSV に保存してください。summary.py は Python 3 の標準ライブラリのみで動作します。ピークワーキングセットの取得は Windows 専用です。音質評価用の音声・認識器は付属しません。
