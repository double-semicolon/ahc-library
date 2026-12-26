---
title: 重みつきのマス目の最短路（ダイクストラ・0-1 BFS・経路の復元）
area: grid
words: [ダイクストラ, dijkstra, 重みつき, コストつきの最短路, マスごとにコストが違う, 辺ごとにコストが違う, 通るのにかかる時間, 移動コスト, 0-1 BFS, 01BFS, コストが 0 と 1, 壁を壊す回数, 向きを変える回数, 経路復元, UDLR, 最短路を何度も求める, priority_queue が遅い, 配列を使い回す, マス目, 最小コストの道]
---

# 重みつきのマス目の最短路（ダイクストラ・0-1 BFS・経路の復元）

マスに入るコストや、隣へ動くコストが場所ごとに違うマス目で、最短路と道順（`UDLR`）を求める。何千回も呼べるように、配列を作り直さない形にしてある。

## 使う場面

- マスごとに「通るのにかかる時間・費用」が違う（荒れた道、掘る固さ、混み具合）。
- 辺ごとにコストが違う（道の長さを推定しながら走る。[AHC003](../problems/ahc003.md) の形）。
- 「すでに道がある所は 0、新しく作る所は 1」のように、**コストが 0 と 1 だけ**。→ ダイクストラより速い 0-1 BFS を使う。
- 評価関数に「通ってほしくない所に罰を足した距離」を使いたい（他の駒の通り道を避ける、など）。

コストがどこも同じ（1歩 1）なら [速い BFS](grid_bfs.md) を使う。下の実測では、同じ盤面で BFS はダイクストラの約 4 倍速い。

## やり方

1. 盤面を部品 [grid.h](../src/grid/grid.md) の `Grid` にする。`g.to[v][d]` が「番号 `v` のマスから方向 `d`（0 = 上、1 = 下、2 = 左、3 = 右）へ動いた先の番号。壁や外なら -1」。
2. コストを「`v` から方向 `d` で `u` へ動くときいくらか」を返す関数にして渡す。マスごとのコストなら `u` だけ見る。辺ごとなら `v` と `d` を見る。
3. 何度も呼ぶので、距離の表を毎回作り直さない。「何回目の呼び出しで書いた値か」を `seen` に書いておき、回数 `now` を1増やすだけで全部消えたことにする（[速い BFS](grid_bfs.md) と同じ考え方）。
4. 道順は、各マスに「どの方向で入ってきたか」を `from` に残し、ゴールから逆にたどる。

## 雛形

ダイクストラ。

```cpp
#include "grid/grid.h"

struct GDijk
{
    const Grid &g;
    int now = 0;
    vector<int> dist, seen, from;
    vector<ll> hp;
    GDijk(const Grid &g_) : g(g_), dist(g_.n), seen(g_.n), from(g_.n) {}
    template <class F> void run(int s, F cost, int goal = -1)
    {
        now++;
        hp.clear();
        seen[s] = now, dist[s] = 0, from[s] = -1;
        hp.push_back(s);
        while (!hp.empty())
        {
            pop_heap(hp.begin(), hp.end(), greater<>());
            ll x = hp.back();
            int v = x & 0xFFFFF, dv = x >> 20;
            hp.pop_back();
            if (dv > dist[v]) continue;
            if (v == goal) break;
            rep(d, 4)
            {
                int u = g.to[v][d];
                if (u < 0) continue;
                int c = cost(v, d, u);
                if (c < 0) continue;
                int nd = dv + c;
                if (seen[u] == now && dist[u] <= nd) continue;
                seen[u] = now, dist[u] = nd, from[u] = d;
                hp.push_back((ll)nd << 20 | u);
                push_heap(hp.begin(), hp.end(), greater<>());
            }
        }
    }
    int get(int v) const { return seen[v] == now ? dist[v] : -1; }
    string path(int t) const
    {
        string res;
        if (seen[t] != now) return res;
        for (int v = t; from[v] >= 0; v = g.to[v][from[v] ^ 1]) res += DCH[from[v]];
        reverse(res.begin(), res.end());
        return res;
    }
};
```

使い方（マス `u` に入るコストが `w[u]` のとき）。

```c++
Grid g(h, w0);
GDijk dj(g);
dj.run(s, [&](int v, int d, int u) { return w[u]; });
int len = dj.get(t);
string route = dj.path(t);
```

コードの説明。

- `GDijk dj(g);`：最初に1回だけ作る。配列はここで確保し、あとは使い回す。
- `dj.run(s, cost)`：番号 `s` から全マスへの最短コストを求める。`cost(v, d, u)` は「`v` から方向 `d` で `u` へ動くコスト」を返す関数。**0 以上の整数**。負を返すと「そこは通れない」の意味になる（一時的に通行止めにしたいマスに使う）。
  - マスごとのコスト: `return w[u];`
  - 辺ごとのコスト: `return ew[v][d];`（`ew[v][d]` と、逆向きの `ew[u][d ^ 1]` を同じ値にしておく）
  - 罰つき: `return 1 + 10 * used[u];`（他の駒が通るマスを避けたい、など）
- `dj.run(s, cost, t)`：`t` の距離が決まった時点でやめる。`t` が近いときに速い。このとき **`t` 以外のマスの `get` は信用しない**（まだ途中の値が入っている）。`get(t)` と `path(t)` だけ使う。
- `dj.get(v)`：直前の `run` での最短コスト。届かなければ -1。`dist[v]` を直接読まない（前の呼び出しの値が残っている）。
- `dj.path(t)`：`s` から `t` への道順を `UDLR` で返す。届かない、または `t == s` なら空文字列。`from[v]` は「`v` に入ってきた方向」なので、`g.to[v][from[v] ^ 1]`（逆向きに1歩）で1つ前のマスに戻れる。`d ^ 1` が逆向きになるのは `Grid` の方向の並び（上・下・左・右）のおかげ。
- `hp`：ヒープ（一番小さいものをすぐ取り出せる並び）を `vector` の上に `push_heap` / `pop_heap` で作っている。`priority_queue` と同じ動きで、`clear()` しても確保した領域が残るぶん速い。
- ヒープに入れるのは「距離とマスの番号を1つの `ll` に詰めた数」`(ll)nd << 20 | u`。上の桁が距離なので、数の大小がそのまま距離の大小になる。取り出すときは `x & 0xFFFFF` が番号、`x >> 20` が距離。`pair` を比べるより速い。**番号に 20 ビット使うので、マス数は 100 万（1024×1024）まで**。
- 距離は `int`。コストの合計が 20 億を越えるなら `dist`, `dv`, `nd` を `ll` にする。

コストが 0 と 1 だけのときの 0-1 BFS。コスト 0 の移動は列の前に、コスト 1 の移動は列の後ろに入れると、ヒープなしで小さい順に取り出せる。

```cpp
struct Bfs01
{
    const Grid &g;
    int now = 0;
    vector<int> dist, seen, from, dq;
    Bfs01(const Grid &g_) : g(g_), dist(g_.n), seen(g_.n), from(g_.n), dq(8 * g_.n + 2) {}
    template <class F> void run(int s, F cost)
    {
        now++;
        int qh = 4 * g.n, qt = qh;
        seen[s] = now, dist[s] = 0, from[s] = -1;
        dq[qt++] = s;
        while (qh < qt)
        {
            int v = dq[qh++];
            rep(d, 4)
            {
                int u = g.to[v][d];
                if (u < 0) continue;
                int c = cost(v, d, u);
                if (c < 0) continue;
                int nd = dist[v] + c;
                if (seen[u] == now && dist[u] <= nd) continue;
                seen[u] = now, dist[u] = nd, from[u] = d;
                if (c == 0) dq[--qh] = u;
                else dq[qt++] = u;
            }
        }
    }
    int get(int v) const { return seen[v] == now ? dist[v] : -1; }
    string path(int t) const
    {
        string res;
        if (seen[t] != now) return res;
        for (int v = t; from[v] >= 0; v = g.to[v][from[v] ^ 1]) res += DCH[from[v]];
        reverse(res.begin(), res.end());
        return res;
    }
};
```

- 使い方は `GDijk` と同じ。`cost` が返すのは **0 か 1**（負なら通れない）。2 以上を返すと答えが狂う。
- `dq`：前にも後ろにも入れられる列を、1本の配列の真ん中（`4 * n` 番目）から使い始めて作っている。マスが列に入るのは距離が良くなったときだけで、1マスにつき数回までなので、前後に `4 * n` ずつあればあふれない。
- 例: 「道がもうあるマスは 0、無いマスは 1」で `run` すると、`get(t)` が「`s` から `t` をつなぐのに新しく要る道の数」になる。`path(t)` をたどって道を足せば、既存の道をなるべく使ってつなげる。
- 0-1 BFS の出番は多い。「壁を壊す回数を最小に」「向きを変える回数を最小に」も同じ形（後者は状態を（マス, 向き）にする。[滑る移動・向きつきの BFS](grid_slide.md)）。

## 実測

50×50、隣どうしの間の壁を 1 割の辺に置いた盤面、`-O2`。始点は毎回乱数。「素直な書き方」は、呼ぶたびに `vector<ll>` の距離の表を作り、`priority_queue<pair<ll, ll>>` を使うもの。

| 何を（各 5000 回） | 時間 | 1回あたり |
|---|---|---|
| ダイクストラ（素直な書き方）、マスのコスト 1〜9 | 2794 ms | 0.56 ms |
| ダイクストラ（雛形 `GDijk`）、マスのコスト 1〜9 | 793 ms | 0.16 ms |
| `GDijk` をゴール指定で途中でやめる（ゴールは乱数） | 492 ms | 0.10 ms |
| `GDijk`、コスト 0/1 | 1072 ms | 0.21 ms |
| 0-1 BFS（雛形 `Bfs01`）、同じコスト 0/1 | 378 ms | 0.076 ms |
| ふつうの BFS（`g.bfs`、コストなし） | 198 ms | 0.040 ms |

ほかの処理が同時に動いている PC での値で、測るたびに 2 倍ほどぶれた。時間そのものより比を見る。

- 雛形は素直な書き方の 1.6〜3.5 倍速い（ヒープの中身を整数1つに詰めたぶんと、配列を作り直さないぶん。ヒープを `pair` のままにした版は素直な書き方の 1.2 倍にとどまった）。
- コストが 0/1 なら、0-1 BFS はダイクストラの 2〜3 倍速い。
- コストが無いなら、BFS はダイクストラの約 4 倍速い（`g.bfs` は呼ぶたびに配列を作る素直な版。[速い BFS](grid_bfs.md) の形ならさらに速い）。
- ゴール指定は、ゴールが乱数の位置でも 4 割ほど速い。ゴールが近いほど効く。

## 落とし穴

- コストなしの問題にダイクストラを使う。BFS で済むなら BFS（上の表）。
- ゴール指定（`run(s, cost, t)`）のあとで、`t` 以外の距離を読む。
- `cost` の中で重い計算をする。`cost` はマス数 × 4 回呼ばれるので、配列を1回引くだけにする。
- 0-1 BFS に 2 以上のコストを渡す。コストが 0, 1, 2 の3種類ならダイクストラにする。
- 盤面が変わらず、コストも変わらないのに毎回求め直す。変わらないなら最初に全部の始点から求めて表にする（50×50 なら 2500 回で、上の表から 1 秒ほど。行き先になるマスが少ないなら、そのマスからだけ求める）。
- 道順の同点。同じコストの道が何本もあると、いつも同じ側（先に見た方向）に寄る。道を散らしたいなら、コストに小さな乱数を足す（`return w[u] * 16 + rng.rnd(4);` のように、元のコストの大小が変わらない大きさで）。

## 使われた過去問

- [AHC003](../problems/ahc003.md)：辺の長さを推定しながら、その時点の推定値でダイクストラして道を出す
- [AHC046](../problems/ahc046.md)：「過去にブロックを置いたことにする」操作をコスト 2 として 0-1 BFS かダイクストラ
- [AHC005](../problems/ahc005.md)：道の重みがあるので、点どうしの距離を先にダイクストラで全部出す
- [AHC018](../problems/ahc018.md)：推定した硬さを重みにした最短路で道を引き直す

## 関連

- [速い BFS](grid_bfs.md)：コストがどこも同じとき
- [滑る移動・向きつきの BFS](grid_slide.md)：状態が（マス, 向き）のとき
- [複数の駒を動かす](grid_multi.md)
- [grid.h](../src/grid/grid.md)、[マス目の手順書](../guide/grid.md)
