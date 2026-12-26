---
title: 時刻印つきの配列（Stamp）
status: 検証済み
area: speed
words: [訪問済みの配列を毎回消す, visited を毎回初期化, 訪問印, 時刻印, タイムスタンプ, timestamp, 一括クリア, O(1) でクリア, fill が遅い, 配列の初期化が遅い, BFS を何度もやる, 毎回 vector を作り直す, Stamp, 世代番号]
---

# 時刻印つきの配列（Stamp）

「訪問済みか」の配列を、全部まとめて O(1) で消せるようにしたもの。BFS を何万回もくり返すときに、毎回の初期化が要らなくなる。

コード: [stamp.h](stamp.h)

## 使う場面

- 1回の評価や近傍の中で BFS・DFS をして、そのたびに `visited` を全部 `false` に戻している。
- 1回に触る場所は少ない（数十マス）のに、配列全体（数千〜数万）を毎回消していて、そこが時間の大半になっている。
- 距離や個数のような値つきの配列を毎回 -1 で埋め直している（`StampArr`）。

## 使い方

各頂点 s から届く頂点の数 `res[s]` を、BFS を n 回やって数える例。`g` は隣接リスト。

```cpp
#include "core/stamp.h"

Stamp seen(n);
vll res(n, 0), que;
rep(s, n)
{
    seen.clear();
    que.assign(1, s);
    seen.set(s);
    rep(h, que.size())
    {
        ll u = que[h];
        res[s]++;
        for (ll v : g[u])
            if (seen.visit(v)) que.push_back(v);
    }
}
```

- `Stamp seen(n)`：長さ n。最初は全部「印なし」。ループの外で1回だけ作る。
- `seen.clear()`：全部の印を消す。中では「今の番号 `now`」を 1 増やすだけ。
- `seen.set(s)`：s に印を付ける（s の欄に今の番号を書く）。
- `seen.visit(v)`：v に印が無ければ付けて `true`、もう付いていれば `false`。「初めて来たなら進む」が1行で書ける。
- `seen.has(v)`：印が付いているか（欄の番号が今の番号と同じか）。
- 仕組み：`bool` の代わりに「最後に印を付けたときの番号」を覚える。番号を進めれば、古い印は全部「今の番号と違う」ので消えたことになる。

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `Stamp seen(n)` | 作る | O(N) |
| `seen.clear()` | 全部の印を消す | O(1) |
| `seen.set(i)`、`seen.unset(i)` | 印を付ける、1つだけ消す | O(1) |
| `seen.has(i)` | 印があるか | O(1) |
| `seen.visit(i)` | 無ければ付けて `true` | O(1) |

値を持たせたいときは `StampArr<T>` を使う。`clear()` で全部が最初の値に戻る。

```c++
StampArr<ll> dist(n, -1);
dist.clear();
dist.set(s, 0);
ll d = dist.get(v);
dist.ref(v) += 3;
```

- `StampArr<ll> dist(n, -1)`：長さ n、最初の値（`clear` で戻る値）が -1。
- `dist.set(i, x)` で書く、`dist.get(i)` で読む。`dist.ref(i)` は書き換えられる形で返す（`+=` などに使う）。どれも O(1)。`clear()` も O(1)。

実測（`-O2`、手元の PC）：長さ 10000 の配列で「全部消して 20 か所に印を付ける」を 10^5 回。`Stamp` 2.6 ms、`vector<char>` を毎回 `fill` して 19.8 ms、`vector<bool>` を毎回作って 12.8 ms、`vll` を毎回作って 254 ms。触る場所が少なく配列が大きいほど差が開く。

## 落とし穴

- `clear()` を呼び忘れると、前回の印が残る。BFS の先頭に必ず書く。
- 入れ子で使う（BFS の中で別の BFS を呼ぶ）ときは、`Stamp` を別々に持つ。同じものを使うと、内側の `clear()` で外側の印が消える。
- ビームサーチの状態の中には入れない（長さ N のコピーが要る）。状態の外に1個置いて使い回す。
- 番号は `int`。`clear()` を 21 億回呼ぶと一巡するので、そのときだけ配列を全部 0 に戻している（そのまま使ってよい）。

## 関連

- [添字の集合](index_set.md)：印を付けたものを後で全部たどりたいとき
- [高速化の手順](../../guide/speed.md)
- [速い集合・表](hash_set.md)：同じ「番号を進めて一括で消す」を使っている

検証: [test/core/stamp_test.cpp](../../test/core/stamp_test.cpp)（`vector<bool>` と突き合わせ、番号が一巡するときも確認）
