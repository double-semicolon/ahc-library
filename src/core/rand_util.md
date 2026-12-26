---
title: 乱数の道具
status: 検証済み
area: math
words: [ランダムに並べ替える, シャッフル, shuffle, ランダムな順列, 重みに比例して選ぶ, 重み付きで1つ選ぶ, ルーレット選択, 確率に比例, 累積和で選ぶ, alias method, エイリアス法, 重複なく k 個選ぶ, 異なる2つを選ぶ, ランダムな区間, 正規分布の乱数, ガウス乱数, rng の使い方, 乱数]
---

# 乱数の道具

テンプレートの `rng` を使って、並べ替え・重みつきの選択・重複なしの選択などをする関数の集まり。

コード: [rand_util.h](rand_util.h)

## 使う場面

- 初期解をランダムな順番で作る、試す順番を毎回変える（`shuffle_vec`、`rand_perm`）。
- 「良さそうな候補ほど高い確率で選ぶ」をしたい（`pick_weighted`、`AliasTable`）。
- 近傍で、違う2つの位置や、区間をランダムに選ぶ（`rand_pair`、`rand_range`、`sample_k`）。
- 入力の作り方が正規分布のときに、自分でテストケースを作る（`rand_normal`）。

`std::shuffle` や `uniform_int_distribution` でも書けるが、別の乱数（`mt19937`）を用意する必要があり、遅い。

## 使い方

`n` は個数（2 以上）、`w` は長さ n の重み（`vector<double>`、0 以上、合計は正）。

```cpp
#include "core/rand_util.h"

vll ord = rand_perm(n);
shuffle_vec(ord);
ll i1 = pick_weighted(w);
AliasTable al(w);
ll i2 = al.pick();
vll ks = sample_k(n, 2);
auto [a, b] = rand_pair(n);
auto [l, r] = rand_range(n);
double z = rand_normal();
```

- `rand_perm(n)`：0〜n-1 をランダムに並べた `vll`。どの並びも同じ確率。
- `shuffle_vec(ord)`：`vector` の中身をランダムに並べ替える。中身の型は何でもよい。
- `pick_weighted(w)`：`w[i]` に比例した確率で添字 i を1つ返す。重み 0 の添字は選ばれない。毎回、合計を出してから前から引いていくので O(N)。重みが毎回変わるとき（貪欲の候補の点数から選ぶ、など）に使う。
- `AliasTable al(w)`：同じ重みで何度も引くとき用。作るのに O(N)、`al.pick()` は1回 O(1)。重みが変わったら `al.build(w)` で作り直す。
- `sample_k(n, k)`：0〜n-1 から、重複なく k 個（k は n 以下）。返る順番もランダム。
- `rand_pair(n)`：0〜n-1 から違う2つ `(a, b)`。a < b とは限らない。
- `rand_range(n)`：0〜n の中の、空でない半開区間 `[l, r)`。2-opt の反転区間などに。長さは一様ではない（短い区間も長い区間も出る）。長さを決めたいなら `ll len = rng.rnd(1, 11); ll l = rng.rnd(n - len + 1);` のように自分で書く。
- `rand_normal()`：平均 0、標準偏差 1 の正規分布。平均 m、標準偏差 s にするなら `m + s * rand_normal()`。

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `shuffle_vec(a)` | 並べ替える | O(N) |
| `rand_perm(n)` | ランダムな順列 | O(N) |
| `pick_weighted(w)` | 重みに比例して1つ | O(N) |
| `AliasTable al(w)`、`al.build(w)` | 表を作る | O(N) |
| `al.pick()` | 重みに比例して1つ | O(1) |
| `sample_k(n, k)` | 重複なく k 個 | k が小さければ O(k^2)（k ≤ 32）、n の 1/4 以上なら O(N) |
| `rand_pair(n)`、`rand_range(n)` | 違う2つ、区間 | O(1) |
| `rand_normal()` | 正規分布 | O(1) |

実測（`-O2`、手元の PC、10^6 回引く）：

| 重みの個数 | `pick_weighted` | 累積和を作っておいて `lower_bound` | `AliasTable` |
|---|---|---|---|
| 10 | 27 ms | 17 ms | 5 ms |
| 1000 | 1724 ms | 50 ms | 7 ms |

- `AliasTable` を作る時間は、1000 個で1回 約 0.008 ms。
- `shuffle_vec` は 1000 個を 1000 回で 1.4 ms。`std::shuffle` と `mt19937_64` では 7.1 ms。
- `sample_k(1000, 3)` は 10^5 回で 7.8 ms。

## 書き換えるとき

- 重みが1か所ずつ変わり、そのたびに引く（N が大きい）ときは、どちらの方法も合わない。重みを BIT に入れて、合計に乱数を掛けた値で二分探索する（1点更新 O(log N)、選ぶのも O(log N)）。
- 重みを `exp(点数 / 温度)` にすると、温度が低いほど良い候補に偏る。点数の差が大きいと `exp` があふれるので、最大の点数を引いてから `exp` に入れる。
- `sample_k` は k が 33 以上で n の 1/4 未満のとき、中で `unordered_set` を使うので遅い（n = 10^5、k = 100 で1回 約 0.014 ms）。内側のループで何度も呼ぶなら、[時刻印](stamp.md) で重複を見る形に書き直す。

## 落とし穴

- `pick_weighted` に全部 0 の重みを渡すと、0 番が返る。候補が無いことは呼ぶ前に確かめる。負の重みは渡さない（確率がずれる）。
- `AliasTable` に合計が 0 の重みを渡すと壊れる（0 で割る）。
- `rand_pair(1)` は呼べない（違う2つが無い）。
- 乱数の種はテンプレートの `rng` のもの。結果を再現したいときは `rng.seed(数)` を最初に1回呼ぶ。

## 関連

- [添字の集合](index_set.md)：増えたり減ったりする集合から一様に1つ取る
- [高速化の進め方](../../guide/speed.md)

検証: [test/core/rand_util_test.cpp](../../test/core/rand_util_test.cpp)（出る回数が重みどおりか、重複が無いか、範囲に入っているか）
