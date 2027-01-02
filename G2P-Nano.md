# Koyori-G2P Nano

Voice::prepare で UTF-8 から読み・音素・アクセント・生の18次元特徴を生成し、Voice::play で renderControlled に渡す。Controls::frames に phoneCount() 個の配列、Controls::frameCount にその個数を渡すと、音素ごとの長さを128サンプル単位で指定できる。0 の音素はモデルが決める。既存の正規化済みデータには render を使う。1回64音素以内、無音を含む。長文は句点で分割する。Voice は静的に確保し、呼び出しを直列化する。

かな、全角カナ、英数字、単位、記号に対応。英語は内蔵語彙と文字名を使う。漢字の一般変換は未対応。数字直後の「年」はネン（4年はヨネン）。「¥100」「$5」は数字の後に単位を読み、「10〜20」の「〜」はカラと読む。アクセント指定例は {あめが:1}ふる。と {あめが:2}ふる。

実験94の44チャネルint8予測器を使用。未指定の句で Clean03 の動的計画法を使って境界と核を同時に決定する。Clean03 の辞書と重みは含まない。疑問フラグは0/1のまま渡す。撥音Nは保持する。

## PCテスト

    g++ -Isrc -std=c++17 -Os tests/g2p.cpp src/KoyoriVoice.cpp src/frontend/reading.cpp src/koyori.cpp -o g2p.exe
    .\g2p.exe

audio 引数で作業ディレクトリに比較用PCMを出力する。24kHz mono signed 16-bit little endian。NDEBUG は定義しない。

推論用一時領域はモーラ数×352バイト。これに文字列、スタック、Voice本体、音響モデルのメモリが加わる。PCオブジェクトのサイズとマイコンでのフラッシュ消費は異なる。
