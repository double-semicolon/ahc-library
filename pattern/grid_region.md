---
title: マス目を連結な領域に分ける（境界のマスを隣へ移す）
area: grid
words: [領域分割, 区画, 塗り分け, 陣取り, 選挙区, グループ分け, 連結な領域, K 個の領域, 色を塗る, 境界, 境界のマスを移す, 隣接関係, 隣り合う領域, 面積, 領域の和をそろえる, 地図, 区割り, 隣接を保つ]
---

# マス目を連結な領域に分ける（境界のマスを隣へ移す）

全部のマスに 0〜K-1 の色をつけ、同じ色のマスがそれぞれひとつながりになるようにする問題の焼きなまし。近傍は「境界のマス1つを、隣の領域の色に塗り替える」。

## 使う場面

- 「盤面を K 個の連結な領域に分けよ」「各領域の合計・面積をそろえよ」「領域どうしの隣り合い方を保て」。
- スコアが領域ごとの量（合計、面積、隣接）で決まり、1マス塗り替えたときの差が数個の領域だけで計算できる。

長方形に分ける問題は [長方形の近傍](nb_rect.md) のほうが合う。

## やり方

1. **最初の解**: K 個の種マスを選び、そこから同時に BFS で広げる（各マスは最初に届いた種の色）。これで全領域が連結になる。種は乱数でよいが、領域の大きさをそろえたいなら、互いに離れた種を選ぶ。
2. **近傍**: マス p を乱数で選び、上下左右のうち1つを乱数で選んで、その色 b に塗り替えることを試す。p の今の色を a とする。
   - b が a と同じ、または盤面の外なら、やり直す。
   - **a が切れないか**: p の周り8マスのうち色 a のものを見て、表で判定する（[連結を保つ](grid_connect.md) と同じ表。a が p の1マスだけのときも断る）。
   - **b は必ず連結のまま**: p の隣に b があるので。
3. **差分**: 領域ごとに持っている量（合計 `sm`、面積 `area`）を a から引いて b に足す。領域どうしの隣り合い（`adj[a][b]` = 色 a のマスと色 b のマスが辺で接している組の数）は、p の上下左右4マスだけ見て直す。

## 雛形

マスごとに値 `a[r][c]` がある。K 個の連結な領域に分け、領域ごとの値の合計の2乗の和を最小にする（合計がそろうほど小さい）。

```cpp
#include "grid/conn_check.h"

struct RegionSA
{
    int h, w, w2, k;
    int dd[4];
    vector<int> col, area, best_col;
    vector<ll> val, sm;
    vector<vector<int>> adj;
    ll score = 0, best = 0;
    RegionSA(const vvll &a, int k_) : h(a.size()), w(a[0].size()), w2(w + 2), k(k_)
    {
        dd[0] = -w2, dd[1] = w2, dd[2] = -1, dd[3] = 1;
        col.assign((h + 2) * w2, -1);
        val.assign((h + 2) * w2, 0);
        area.assign(k, 0);
        sm.assign(k, 0);
        adj.assign(k, vector<int>(k, 0));
        rep(r, h) rep(c, w) val[(r + 1) * w2 + c + 1] = a[r][c];
        vector<int> que;
        while ((int)que.size() < k)
        {
            int p = (rng.rnd(h) + 1) * w2 + rng.rnd(w) + 1;
            if (col[p] >= 0) continue;
            col[p] = que.size();
            que.push_back(p);
        }
        rep(i, que.size())
        {
            int p = que[i];
            rep(d, 4)
            {
                int q = p + dd[d];
                if (val_in(q) && col[q] < 0) col[q] = col[p], que.push_back(q);
            }
        }
        for (int p : que)
        {
            area[col[p]]++;
            sm[col[p]] += val[p];
            for (int d : {1, 3})
            {
                int q = p + dd[d];
                if (val_in(q) && col[q] != col[p]) adj[col[p]][col[q]]++, adj[col[q]][col[p]]++;
            }
        }
        rep(i, k) score += sm[i] * sm[i];
        best = score, best_col = col;
    }
    bool val_in(int p) const
    {
        int r = p / w2, c = p % w2;
        return 1 <= r && r <= h && 1 <= c && c <= w;
    }
    bool can(int p, int b) const
    {
        int a = col[p];
        return b >= 0 && a != b && conn_tab.ok4[nb8(col.data(), p, w2, a)];
    }
    ll delta(int p, int b) const
    {
        ll x = val[p], sa = sm[col[p]], sb = sm[b];
        return (sa - x) * (sa - x) + (sb + x) * (sb + x) - sa * sa - sb * sb;
    }
    void apply(int p, int b)
    {
        int a = col[p];
        score += delta(p, b);
        rep(d, 4)
        {
            int q = col[p + dd[d]];
            if (q < 0) continue;
            if (q != a) adj[a][q]--, adj[q][a]--;
            if (q != b) adj[b][q]++, adj[q][b]++;
        }
        sm[a] -= val[p], sm[b] += val[p];
        area[a]--, area[b]++;
        col[p] = b;
    }
    void run(ll iters, double t0, double t1)
    {
        double temp = t0;
        rep(it, iters)
        {
            if ((it & 255) == 0) temp = t0 * pow(t1 / t0, (double)it / iters);
            int p = (rng.rnd(h) + 1) * w2 + rng.rnd(w) + 1;
            int b = col[p + dd[rng.rnd(4)]];
            if (!can(p, b)) continue;
            ll dl = delta(p, b);
            if (dl <= 0 || rng.rnd01() < exp(-dl / temp))
            {
                apply(p, b);
                if (score < best) best = score, best_col = col;
            }
        }
    }
    int color(int r, int c) const { return best_col[(r + 1) * w2 + c + 1]; }
};
```

コードの説明。

- `RegionSA s(a, k); s.run(回数, 最初の温度, 最後の温度);` のあと、`s.color(r, c)` が一番よかった解でのマス `(r, c)` の色。`s.best` がそのスコア。
- `col`：マスの色。番兵つきの1次元（外周は -1）。マス `(r, c)` の番号は `(r + 1) * w2 + c + 1`。
- コンストラクタの前半：種を k 個選び、`que` を使って同時に BFS で広げる。後半：面積・合計・隣接を数える（隣接は下と右だけ見て、同じ組を2回数えない）。
- `can(p, b)`：塗り替えてよいか。`nb8(col.data(), p, w2, a)` が「周り8マスのうち色 a のもの」のビット、`conn_tab.ok4[...]` が「a から p を抜いても a が切れない」。`b >= 0` は盤面の外（番兵）を除く。
- `delta(p, b)`：スコアの増える量。**自分の問題のスコアに合わせて書き換える所。** 変わるのは a と b の2領域だけなので、その2つのぶんだけ計算する。
- `apply(p, b)`：実際に塗り替える。`adj` の更新は、p の上下左右のマスの色 q ごとに「(a, q) の接し方が1つ減り、(b, q) が1つ増える」。q が a 自身・b 自身のときは数えない。
- `adj` を使う場面：「もとの地図で隣り合っていた領域どうしは隣り合ったまま、隣り合っていなかった領域どうしは隣り合わないまま」が条件の問題。`apply` の前に、`adj[a][q]` が 1 → 0 になる組や、`adj[b][q]` が 0 → 1 になる組が無いかを同じ4マスで数えて、あれば断る。隣接がスコアにも条件にも出ない問題では、`adj` の行を全部消す。
- 面積に下限・上限があるなら、`can` に `area[a] - 1 >= 下限 && area[b] + 1 <= 上限` を足す。

### 隣接の表を「保つべき条件」として使う

「もとの地図で隣り合っていた色どうしは隣り合ったまま、隣り合っていなかった色どうしは隣り合わないまま」が条件のときは、最初の `adj` から「隣り合っているべきか」の表 `need` を作り、`need` と食い違っている組の数 `bad` を持つ。組 (a, q) が減って 0 になる向きと、組 (b, q) が増えて 0 でなくなる向きの**両方**を、同じ `ch` で数える。

```cpp
struct AdjKeep
{
    vector<vector<int>> adj;
    vector<vector<char>> need;
    int bad = 0;
    void init(const vector<vector<int>> &a)
    {
        ll k = a.size();
        adj = a;
        need.assign(k, vector<char>(k, 0));
        rep(x, k) rep(y, k) need[x][y] = a[x][y] > 0;
        bad = 0;
    }
    void ch(int x, int y, int v)
    {
        bad -= (adj[x][y] > 0) != need[x][y];
        adj[x][y] += v, adj[y][x] += v;
        bad += (adj[x][y] > 0) != need[x][y];
    }
};
```

- `init(a)`：最初の地図で数えた `adj` を渡す。そのときの「0 か、0 でないか」を `need` に覚える。
- `ch(x, y, v)`：色 x と色 y が接している組の数を v（+1 か -1）だけ変える。変える前に、この組が食い違っていたら `bad` から引き、変えた後に食い違っていたら足す。減って 0 になった（隣り合いが消えた）ときも、増えて 0 でなくなった（新しく隣り合った）ときも、ここで拾える。
- 使い方：`apply` の中の `adj[a][q]--, adj[q][a]--` を `ch(a, q, -1)` に、`adj[b][q]++, adj[q][b]++` を `ch(b, q, 1)` に替える。塗り替えた後に `bad == 0` なら条件を満たしている。`bad > 0` なら塗り戻す（`apply(p, a)` で戻る）か、近くをもう1マス塗り替えて直す（[破って続けて直す](repair_move.md)）。
- **外が色 0 の問題（盤面の外も 1 つの色として隣接を数える問題。AHC024）は、番兵を -1 ではなく 0 にする。** `col` を 0 で埋め、`adj` を数えるときも `apply` でも `q < 0` で飛ばさない。外周のマスと外との隣り合いが、色 0 との隣り合いとしてそのまま数えられる。実際のコードは [通し例 AHC024](../example/ahc024.md)。

## 実測

値は 1〜99 の乱数、200 万回、温度 3000 → 3、`-O2`、10 ケースの平均。「差」は、領域の合計の最大と最小の差。

| 盤面 | 時間 | 毎秒の回数 | 最初の解の差 | 焼きなまし後の差 |
|---|---|---|---|---|
| 30×30、K = 10 | 60 ms | 3350 万 | 7376 | 3.9 |
| 50×50、K = 20 | 53 ms | 3800 万 | 12733 | 4.9 |

毎秒の回数には、内側のマスを選んでやり直した回も入っている。

## 調整するところ

- **動かすマスの選び方**: 雛形は全マスから選ぶので、領域の内側のマス（4方向とも同じ色）を選んだ回はむだになる。境界のマスの割合が小さい（領域が大きい）ときは、色の違う隣どうしの組を [index_set](../src/core/index_set.md) で持って、そこから選ぶ。
- **温度**: スコアが2乗の和だと、差分の大きさが領域の合計に比例して大きい。最初の温度は「序盤に受理される悪化の量」を出力して決める（[温度の決め方](sa_temp.md)）。
- **細長い領域・輪になった領域**は、表が断る手が増えて動きにくい。最初の解で種を離して置く。

## 落とし穴

- a の連結だけ確かめて、b の側（p の隣に b があるか）を確かめない。雛形は b を「p の隣の色」から選んでいるので自動的に満たすが、b を別の方法で選ぶと壊れる。
- 領域が消える（面積 0）。`ok4` は「上下左右に同じ色が無い」ときも `false` なので、最後の1マスは外れない。自前の判定に替えるときはこの場合を忘れない。
- 2マスを同時に塗り替える近傍（交換）は、1マスずつ順に判定して順に適用する。2マスが隣どうしのとき、同時に判定すると互いを当てにして壊れる。

## 使われた過去問

- [AHC024](../problems/ahc024.md)：境界の1マスを隣の区の色に塗り替える
- [AHC039](../problems/ahc039.md)：切り替えるマスを領域の境目から選ぶ
- [AHC023](../problems/ahc023.md)：月ごとの空き領域を1マス増減する

## 関連

- [連結を保つ](grid_connect.md)：表の判定の向き（断りすぎることはあるが、壊すことはない）
- [conn_check](../src/grid/conn_check.md)
- [割り当ての近傍](nb_assign.md)：連結の条件が無い割り当て
- [マス目の手順書](../guide/grid.md)
