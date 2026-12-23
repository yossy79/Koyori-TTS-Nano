# ブラウザ版 v2.0

docs/index.html を直接開けます。配布時は docs 全体を使い、話者と利用条件の表示を保持してください。外部への入力送信はありません。Web Worker が漢字を含む区間にだけ reader.js を使い、全入力を G2P Nano の convertRaw と A34 の renderRaw に渡します。再生は Web Audio の 24 kHz モノラルです。

## 再生成

リポジトリ直下で .build を作成し、WASI SDK 25 の clang++ と Python 3 で実行します。

~~~sh
clang++ -std=c++17 -O3 -fno-exceptions -mexec-model=reactor -Wl,-z,stack-size=262144 -Wl,--strip-all tools/web/web.cpp src/koyori.cpp src/frontend/reading.cpp -o .build/nano.wasm
python tools/web/pack.py
python tools/web/pack.py --check
~~~

重みや C++ の変更時は必ず再コンパイルしてください。pack.py は読み推定器と WASM を JavaScript に埋め込み、規約と帰属一覧も同期します。入力欄上の要約は docs/index.html にあるため、規約変更時は合わせて確認してください。

## テスト

Chrome、Node.js と playwright-core が必要です。tests/browser.cjs はローカルファイルを開き、通信の有無、モバイル幅、利用条件、例文、手動指定、漢字の読み修正、再生・停止、入力上限を確認します。

~~~sh
npm install --prefix .build playwright-core
NODE_PATH=.build/node_modules node tests/browser.cjs
~~~

PC版との比較には [G2Pテスト](../../G2P-Nano.md) を audio 引数付きでリポジトリ直下で実行し、環境変数 CHECK_PCM=1 を設定して同じテストを実行します。8文の長さと相対RMS誤差を確認します。
