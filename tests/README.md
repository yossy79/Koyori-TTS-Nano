# 回帰テスト

ルートで .build を作成し、C++17 対応のコンパイラで実行します。

~~~sh
g++ -std=c++17 -O2 tests/smoke.cpp src/koyori.cpp -o .build/smoke
.build/smoke
g++ -std=c++17 -O2 -DKOYORI_TONE tests/smoke.cpp src/koyori.cpp -o .build/tone
.build/tone
~~~

7文の長さ、複素FFTと実数FFTの出力誤差、無効入力の拒否、コールバック中断後の再合成を確認します。ブラウザ版の試験は [Web ビルド手順](../tools/web/README.md) を参照してください。
