# ブラウザ版の構成

docs/assets/nano.js は読み推定器と つくよみちゃんモデル・アクセント推定器・LF-DDSP テーブルを含みます。配布時は docs 全体を使い、入力前の条件表示と licenses.html を維持してください。リポジトリ直下で python tools/sync_notice.py を実行すると NOTICE.md から各表示を更新できます。

docs/app.js がローカルファイルでも起動できるようにBlob Workerを作る。docs/engine.js で漢字を含む区間をかなに変換し、reading.cpp が音素とアクセント特徴を作る。例文はこの変換を省き、実機入力を使う。web.cpp は実機と共通の src/koyori.cpp を組み込み、24 kHz PCMを返す。実機固有のI2S・表示・SIMDは使用しない。モデル推論と合成をブラウザ内で実行する。漢字の読み・アクセントの精度は保証しない。

## 再生成

Python 3 と WASI SDK 25 を使用します。リポジトリのルートで .build ディレクトリを作成し、以下を実行します。

~~~sh
clang++ -std=c++17 -O3 -fno-exceptions -mexec-model=reactor -Wl,-z,stack-size=262144 -Wl,--strip-all tools/web/web.cpp src/koyori.cpp src/frontend/reading.cpp -o .build/nano.wasm
python tools/web/pack.py
~~~

clang++ は WASI SDK のものを使用します。重みと読み推定器は models に収録しています。

## Chromeでの確認

~~~sh
npm install --prefix .build playwright-core --ignore-scripts
node tests/browser.cjs
~~~

画面幅390pxと1280px、例文のサンプル数、かな・漢字入力、長文拒否、読み修正、Web Audio での停止・再再生、保存リンクがないことを検査する。実機との波形完全一致やSafariの動作は未検証。
