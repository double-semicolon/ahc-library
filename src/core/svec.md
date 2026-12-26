---
title: 固定長の可変配列（SVec）
status: 検証済み
area: speed
words: [ヒープを使わない配列, 状態のコピーが遅い, vector のコピーが遅い, 上限が決まった配列, 固定長配列, static vector, inplace_vector, small vector, スタックに置く配列, ビームの状態に vector, push_back できる配列, メモリ確保が遅い, SVec]
---

# 固定長の可変配列（SVec）

`vector` のように `push_back` できるが、入る個数の上限を最初に決めておく配列。メモリを別の場所に取りに行かないので、作るのもコピーも速い。

コード: [svec.h](svec.h)

## 使う場面

- ビームサーチや探索の状態の中に、長さが変わる列（置いた品物、通った道、候補の一覧）を持ちたい。`vector` で持つと、状態をコピーするたびにメモリの確保が走って遅い。
- 関数の中で、小さい一時的な配列（隣のマスの一覧、候補 数個）を毎回作っている。
- 個数の上限が分かっていて小さい（数個〜数百個）。上限が分からない、または数万を超えるなら `vector` のままにして、外で1回作って使い回す。

## 使い方

```cpp
#include "core/svec.h"

struct State
{
    SVec<short, 64> path;
    ll score = 0;
};
State a;
a.path.push_back(3);
a.path.push_back(8);
State b = a;
b.path.pop_back();
b.path.push_back(5);
ll len = b.path.size();
for (short x : b.path) b.score += x;
```

- `SVec<short, 64>`：中身の型が `short`、最大 64 個。構造体の中にそのまま 64 個分の場所を持つ。
- `push_back`、`pop_back`、`back()`、`[i]`、`size()`、`empty()`、`clear()`、`for (x : v)` は `vector` と同じ書き方。
- `State b = a;`：構造体をまるごと写すだけ。メモリの確保は起きない。
- 上限を超えて `push_back` すると `assert` で止まる。提出するときも付けたままでよい（重くない）。上限は、問題の制約から言える最大に少し余裕を足して決める。
- 中身の型は、コピーが単純な型（数、`pair`、数だけの構造体）にする。`string` や `vector` を入れると速さの利点が消える。

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `push_back(x)`、`pop_back()`、`back()` | 末尾に足す、末尾を消す、末尾を見る | O(1) |
| `v[i]`、`size()`、`empty()`、`full()` | i 番目、個数、空か、上限まで入っているか | O(1) |
| `clear()` | 空にする | O(1) |
| `resize(m, x)` | 長さを m にする。増えた分は x | O(m) |
| `erase_fast(i)` | i 番目を消す。末尾の要素を i 番目へ移すので、順番は変わる | O(1) |
| `erase(i)` | i 番目を消して後ろを詰める。順番はそのまま | O(個数) |
| `insert(i, x)` | i 番目に入れて後ろをずらす | O(個数) |
| コピー | 上限 N 個分を写す | O(N) |

実測（`-O2`、手元の PC、10^6 回）：

- 40 個入った列を持つ状態を「コピーして1か所変えて書き戻す」：`SVec<short, 64>` 9.5 ms、`vector<short>` 104 ms、`vll` 99 ms。
- 「空の配列を作って 6 個 `push_back`」：`SVec<int, 8>` 1.4 ms、`vector<int>` 334 ms。

## 落とし穴

- 上限を大きくしすぎると、使っていない分までコピーされて遅くなる。`SVec<ll, 10000>` を状態に入れると、1回のコピーが 80 KB になる。使う個数の 2 倍以内を目安に。
- 関数の中に大きな `SVec` を置くと、スタック（関数の一時的な場所）を使い切ることがある。数万個を超えるなら、関数の外に置く。
- `erase_fast` は順番が変わる。順番に意味がある列（経路）には `erase` を使う。
- 回している途中（`for (x : v)` の中）で消すと、飛ばされる要素が出る。後ろから添字で回す。

## 関連

- [高速化の進め方](../../guide/speed.md)（メモリの持ち方）
- [ビームサーチの進め方](../../guide/beam.md)：状態を軽くする
- [添字の集合](index_set.md)：0〜N-1 の集合で、消すのも O(1) にしたいとき

検証: [test/core/svec_test.cpp](../../test/core/svec_test.cpp)（`vector` と突き合わせ）
