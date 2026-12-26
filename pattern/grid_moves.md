---
title: マス目の上を動く操作列を作る（目的地の順番を決めて最短路でつなぐ）
area: grid
words: [ロボット, 駒を動かす, 移動列, 操作列, UDLR, 上下左右に移動, 目的地を回る, 全部のマスを訪れる, 荷物を運ぶ, 掃除, 巡回, 最短路でつなぐ, 複数の駒, 衝突, ぶつからない, すれ違い, 待機, 予約, 時間つきの BFS, ターン数, 障害物]
---

# マス目の上を動く操作列を作る（目的地の順番を決めて最短路でつなぐ）

駒（ロボット、高橋君）がマス目を1歩ずつ動き、出力が `UDLR` の列になる問題の基本形。「どのマスへ、どの順番で行くか」を決める部分と、「そこへ最短で行く道」を作る部分に分ける。

## 使う場面

- 訪れるべきマス（荷物、汚れ、目的地）がいくつもあり、動く歩数（ターン数）が少ないほどよい、または上限がある。
- 壁や障害物がある。駒が複数あってぶつかってはいけない。

## やり方

1. **距離の表を先に作る。** 壁が変わらないなら、全マス間の距離を最初に1回 BFS で作る（[速い BFS](grid_bfs.md)）。以後「a から b まで何歩か」は表を引くだけ。
2. **目的地の順番を決める。** これは距離の表の上での巡回の問題。まず「今いる所から一番近い目的地へ行く」を繰り返して順番を作り、次に 2-opt（順番の一部を逆にする）で縮める。時間が余れば焼きなましにする（[2-opt](tsp_2opt.md)、[Or-opt](or_opt.md)、[経路の手順書](../guide/route.md)）。
3. **道をつなぐ。** 順番が決まったら、隣どうしの目的地を最短路でつないで文字列にする。
4. **出力の前に自分で動かして確かめる。** 作った文字列どおりに駒を動かし、壁を越えていないか、目的地を全部通ったか、歩数の上限を越えていないかを確かめる（提出して WA になるより、手元で `assert` で落ちるほうが早い）。

順番を決めるときの注意。

- 目的地 a から b へ行く途中で、別の目的地 c の上を通ることがある。「通っただけで訪れたことになる」問題なら、つないだあとに実際の道をたどって、もう訪れた目的地を順番から抜き、作り直すと短くなる。
- 「拾ってから届ける」の順番の制約があるなら [集荷と配達](pickup_delivery.md)。駒が何台もあって目的地を分け合うなら [複数台](multi_vehicle.md)。

## 雛形

壁つきのマス目で、スタート `s` から、目的地 `pts` を全部回る道順（戻らなくてよい）を `UDLR` で返す。

```cpp
#include "grid/grid.h"

string visit_all(const Grid &g, int s, const vector<int> &pts)
{
    auto D = g.all_dist();
    int m = pts.size();
    vector<int> ord;
    vector<char> used(m, 0);
    int cur = s;
    rep(i, m)
    {
        int b = -1;
        rep(j, m) if (!used[j] && (b < 0 || D[cur][pts[j]] < D[cur][pts[b]])) b = j;
        used[b] = 1;
        ord.push_back(pts[b]);
        cur = pts[b];
    }
    bool ch = true;
    while (ch)
    {
        ch = false;
        rep(i, m) rep(j, i + 1, m)
        {
            int pre = i == 0 ? s : ord[i - 1];
            ll bef = D[pre][ord[i]] + (j + 1 < m ? D[ord[j]][ord[j + 1]] : 0);
            ll aft = D[pre][ord[j]] + (j + 1 < m ? D[ord[i]][ord[j + 1]] : 0);
            if (aft < bef)
            {
                reverse(ord.begin() + i, ord.begin() + j + 1);
                ch = true;
            }
        }
    }
    string res;
    cur = s;
    for (int t : ord)
    {
        res += g.path(cur, D[t]);
        cur = t;
    }
    return res;
}
```

コードの説明。

- `Grid g(h, w); g.walls(hw, vw);` で作った [Grid](../src/grid/grid.md) を渡す。マスの番号は `g.id(r, c)`（= `r * w + c`）。`s` と `pts` はこの番号。
- `g.all_dist()`：全マス間の距離の表 `D[a][b]`（届かなければ -1）。雛形は、目的地が全部 `s` から届く前提。届かないものがあるなら先に `D[s][p] < 0` のものを `pts` から除く。
- 前半の `rep(i, m)`：一番近い目的地へ行く、を繰り返して順番 `ord` を作る。
- `while (ch)`：2-opt。`ord[i..j]` を逆順にすると、変わるのは「`i` の前から入る所」と「`j` から次へ出る所」の2本だけなので、その2本の長さの和を比べる（`bef` が今、`aft` が逆にしたあと）。短くなるなら逆にする。どの組でも短くならなくなったら終わり。`j` が最後（`j + 1 == m`）のときは出る側が無いので 0。
- 最後の `for`：`g.path(cur, D[t])` が「`cur` から `t` への最短路の文字列」。引数は、**行き先 `t` からの距離の表 `D[t]`**（`D[cur]` ではない）。
- 最後にスタートへ戻る問題なら、`bef`, `aft` の `0` の所を「`ord[j]`（または `ord[i]`）から `s` への距離」にし、最後に `g.path(cur, D[s])` を足す。
- 表を毎回作るのがもったいないなら、`D` を外で1回作って引数で渡す。

## 実測

30×30、隣どうしの間の壁を約 2 割の辺に置いた盤面、目的地 100 個、20 ケースの平均（`-O2`）。一番近い所へ行くだけの順番は 394.1 歩、2-opt のあとは 346.5 歩（12.1% 短い）。時間は距離の表づくりを含めて1回 20 ms。

## 駒が複数あってぶつかってはいけないとき

簡単で効くのは「**順番に1台ずつ道を決め、先に決めた駒が通る時刻とマスを予約しておく**」やり方。あとの駒は、予約されたマスをその時刻に避けて進む（その場で待つ手も使う）。BFS の状態を「マス」から「（時刻, マス）」に広げるだけで書ける。

```cpp
#include "grid/grid.h"

struct Reserve
{
    const Grid &g;
    int tmax, cnt = 0;
    vector<vector<int>> occ;
    Reserve(const Grid &g_, int tmax_) : g(g_), tmax(tmax_), occ(tmax_ + 1, vector<int>(g_.n, -1)) {}
    bool plan(int s, int t, string &res)
    {
        res.clear();
        if (occ[0][s] >= 0) return false;
        int busy = -1;
        rep(i, tmax + 1) if (occ[i][t] >= 0) busy = i;
        vector<vector<char>> from(tmax + 1, vector<char>(g.n, -1));
        from[0][s] = 4;
        int goal = -1;
        rep(i, tmax + 1)
        {
            if (from[i][t] >= 0 && i > busy)
            {
                goal = i;
                break;
            }
            if (i == tmax) break;
            rep(v, g.n) if (from[i][v] >= 0) rep(d, 5)
            {
                int u = d == 4 ? v : g.to[v][d];
                if (u < 0 || from[i + 1][u] >= 0 || occ[i + 1][u] >= 0) continue;
                if (d < 4 && occ[i][u] >= 0 && occ[i][u] == occ[i + 1][v]) continue;
                from[i + 1][u] = d;
            }
        }
        if (goal < 0) return false;
        int v = t;
        for (int i = goal; i > 0; i--)
        {
            int d = from[i][v];
            res += d == 4 ? '.' : DCH[d];
            if (d < 4) v = g.to[v][d ^ 1];
        }
        reverse(res.begin(), res.end());
        v = s;
        rep(i, tmax + 1)
        {
            occ[i][v] = cnt;
            if (i < goal && res[i] != '.') v = g.to[v][dir_of(res[i])];
        }
        cnt++;
        return true;
    }
};
```

コードの説明。

- `Reserve rs(g, tmax);`：`tmax` は考える時刻の上限（ターン数の上限）。`occ[i][v]` は「時刻 `i` にマス `v` にいる駒の番号」（いなければ -1）。メモリは `(tmax + 1) × マス数` 個の `int`。
- `rs.plan(s, t, res)`：`s` から `t` への道を、これまでに予約された駒とぶつからないように探す。見つかれば `res` に `UDLR` と `.`（その場で待つ）の列を入れて `true`。見つからなければ `false`（何も予約しない）。呼んだ順に駒 0, 1, 2, … として予約される。
- `from[i][v]`：時刻 `i` にマス `v` へ「どの手で来たか」（0〜3 が `UDLR`、4 が待機）。-1 はまだ来ていない。時刻の小さい順に広げるので、最初に着いた時刻が一番早い。
- `occ[i + 1][u] >= 0`：次の時刻にそのマスに誰かいるなら行けない。
- `occ[i][u] == occ[i + 1][v]`：行き先 `u` にいま居る駒が、次の時刻に自分の今のマス `v` に来る（入れ替わり）なら行けない。入れ替わりを許す問題ではこの行を消す。
- `busy`：目的地 `t` を、他の駒が最後に通る時刻。着いた駒はそのまま `t` に居続けるものとして予約するので、それより後に着く道だけを答えにする。着いたあと駒が消える（荷物を降ろして終わり、など）問題では、最後の予約の `rep` を `goal` までにし、`busy` を使わない。
- 待機の文字 `.` は問題の出力形式に合わせて変える。

限界: 先に決めた駒はあとの駒のために道を譲らないので、狭い通路で向かい合うと `false` になる。そのときは、駒を決める順番を変えてやり直す（順番を乱数で何通りも試して、一番よいものを採る）、失敗した駒は後回しにして目的地を変える、などで逃げる。

## 落とし穴

- `g.path(s, D[t])` の引数を `D[s]` にしてしまう。**行き先からの距離**を渡す。
- 障害物が途中で変わる（荷物を置く、壁ができる）のに最初の距離の表を使い続ける。変わるなら、その時点の盤面で BFS し直す。
- 歩数の上限を越えたぶんを出力してしまう。越えそうなら、上限までで切るか、目的地を減らす。

## 使われた過去問

- [AHC046](../problems/ahc046.md)：目的地から目的地への最短の行動列をつなぐ
- [AHC005](../problems/ahc005.md)：道を回る順番を決めて、間を最短路でつなぐ

## 関連

- [速い BFS](grid_bfs.md)
- [grid.h](../src/grid/grid.md)
- [経路の手順書](../guide/route.md)、[挿入で経路を作る](route_insert.md)
- [マス目の手順書](../guide/grid.md)
