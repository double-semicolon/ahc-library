---
title: 近傍：順列・並べる順番（入れ替え・差し込み・反転・区間の移動）
area: sa
words: [近傍, 順列, 並べる順番, 訪問順, 処理する順番, 順番を決める, 並べ替え, 2点入れ替え, swap, 挿入, 抜いて差し込む, insert, 区間の反転, reverse, 2-opt, 区間の移動, or-opt, 巡回, 道順, 配達の順, ジョブの順, permutation]
---

# 近傍：順列・並べる順番（入れ替え・差し込み・反転・区間の移動）

解が「0 から n−1 を1回ずつ並べたもの」のとき、焼きなまし・山登りで使う近傍（今の解を少しだけ変える操作）は4つ。どれを使うかは、コストが「隣どうしの組」で決まるか「何番目に置いたか」で決まるかで変わる。

## 使う場面

- 訪れる順番、処理する順番、置く順番を決める問題。解を `vll p`（`p[i]` = i 番目に来るものの番号）で持つ。
- コストが隣どうしで決まる（道順の長さ = 隣り合う2点の距離の合計）→ 反転と区間の移動が強い。差分は O(1)。
- コストが位置で決まる（i 番目に処理すると待ち時間がいくら、など）→ 入れ替えと差し込み。反転は中身の位置が全部変わるので向かない。
- 道順そのものを突き詰めるなら [2-opt](tsp_2opt.md)、[Or-opt](or_opt.md)、[経路・巡回の進め方](../guide/route.md)。ここは順列一般の近傍の書き方。

## やり方

| 近傍 | 何を変えるか | 差分の計算（隣どうしのコスト） | 向いている場面 |
|---|---|---|---|
| 2点入れ替え | `p[i]` と `p[j]` を交換 | 2か所の前後の辺、計4本。O(1) | 位置で決まるコスト。道順には弱い |
| 差し込み | 1つ抜いて別の所へ入れる | 抜く所3本、入れる所3本。O(1)。配列の書き換えは O(距離) | 位置で決まるコスト、締め切りつきの順番 |
| 区間の反転 | `p[l..r)` を逆順に | 両端の辺2本を付け替え。O(1)。書き換えは O(長さ) | 道順（2-opt）。交差がほどける |
| 区間の移動 | 長さ1〜3の区間を抜いて別の所へ | 抜く所と入れる所。O(1) | 道順（Or-opt）。差し込みは長さ1の場合 |

- 道順のように「向きを逆にしても長さが同じ」なら、反転の差分は両端だけで済む。向きで変わる（一方通行、時刻で変わる）なら、区間の中も計算し直す。
- 差分の式を自分で場合分けすると、隣どうしを選んだときに間違えやすい。**いったん変えて、変えた所の周りだけ測り、戻す**（雛形の `d_swap`）と場合分けが要らない。
- 近傍は1種類に絞らず混ぜる。割合の決め方は [近傍の混ぜ方](nb_select.md)。
- 採用の式と温度は [焼きなましの雛形](sa_basic.md)、[温度の決め方](sa_temp.md)。雛形は最小化。最大化なら符号を逆に（`d >= 0 || rng.rnd01() < exp(d / T)`）。

コストが位置で決まるとき（例: `p` の順に仕事をして、仕事 x の終わる時刻 × 重み `w[x]` の合計）は、変えた位置より前は変わらない。前から数えた途中の値を配列に持ち、小さいほうの位置から後ろだけ計算し直す。

```c++
swap(p[i], p[j]);
ll t = pre[min(i, j)], c = cost_pre[min(i, j)];
for (ll k = min(i, j); k < n; k++)
{
    t += len[p[k]];
    c += t * w[p[k]];
}
```

`pre[k]` は k 番目を始める時刻、`cost_pre[k]` は k 番目より前のコストの合計。採用したら同じ範囲の `pre`、`cost_pre` を書き直し、不採用なら `swap` で戻す。入れ替える2つを近い位置から選ぶ（`j = i + 1 + rng.rnd(10)` など）と、計算し直す範囲の意味のある部分が短くなり、変化も小さくなる。

## 雛形

題材: 平面上の n 個の点を全部1回ずつ通って最初に戻る道順（輪）で、長さを最小にする。入れ替え・反転・区間の移動（長さ1なら差し込み）の3つを混ぜる。

```cpp
struct Tour
{
    ll n;
    vector<double> X, Y;
    vll p;
    double cur = 0;
    Tour(vector<double> x, vector<double> y) : n(x.size()), X(x), Y(y), p(x.size())
    {
        iota(p.begin(), p.end(), 0);
        cur = calc();
    }
    double D(ll a, ll b) const { return hypot(X[a] - X[b], Y[a] - Y[b]); }
    double calc() const
    {
        double s = 0;
        rep(i, n) s += D(p[i], p[(i + 1) % n]);
        return s;
    }
    double around(ll i) const { return D(p[(i + n - 1) % n], p[i]) + D(p[i], p[(i + 1) % n]); }
    double d_swap(ll i, ll j)
    {
        double b = around(i) + around(j);
        swap(p[i], p[j]);
        double a = around(i) + around(j);
        swap(p[i], p[j]);
        return a - b;
    }
    void do_swap(ll i, ll j) { swap(p[i], p[j]); }
    double d_rev(ll l, ll r) const
    {
        ll a = p[(l + n - 1) % n], b = p[l], c = p[r - 1], e = p[r % n];
        return D(a, c) + D(b, e) - D(a, b) - D(c, e);
    }
    void do_rev(ll l, ll r) { reverse(p.begin() + l, p.begin() + r); }
    double d_move(ll i, ll len, ll j) const
    {
        ll a = p[i - 1], b = p[i], c = p[i + len - 1], e = p[i + len], u = p[j], v = p[(j + 1) % n];
        return D(a, e) - D(a, b) - D(c, e) + D(u, b) + D(c, v) - D(u, v);
    }
    void do_move(ll i, ll len, ll j)
    {
        if (j >= i + len)
            rotate(p.begin() + i, p.begin() + i + len, p.begin() + j + 1);
        else
            rotate(p.begin() + j + 1, p.begin() + i, p.begin() + i + len);
    }
};

Tour sa_perm(vector<double> X, vector<double> Y, double tl, double t0, double t1, vll pr = {10, 60, 30})
{
    Tour s(X, Y);
    ll n = s.n, w = pr[0] + pr[1] + pr[2];
    vll bp = s.p;
    double best = s.cur, st = timer.ms(), T = t0;
    for (ll it = 0;; it++)
    {
        if ((it & 255) == 0)
        {
            double now = timer.ms();
            if (now >= tl)
                break;
            T = t0 * pow(t1 / t0, (now - st) / (tl - st));
        }
        ll k = rng.rnd(w);
        if (k < pr[0])
        {
            ll i = rng.rnd(n), j = rng.rnd(n);
            if (i == j)
                continue;
            double d = s.d_swap(i, j);
            if (d <= 0 || rng.rnd01() < exp(-d / T))
            {
                s.do_swap(i, j);
                s.cur += d;
            }
        }
        else if (k < pr[0] + pr[1])
        {
            ll l = rng.rnd(n), r = rng.rnd(n + 1);
            if (l > r)
                swap(l, r);
            if (r - l < 2 || r - l > n - 1)
                continue;
            double d = s.d_rev(l, r);
            if (d <= 0 || rng.rnd01() < exp(-d / T))
            {
                s.do_rev(l, r);
                s.cur += d;
            }
        }
        else
        {
            ll len = rng.rnd(1, 4), i = rng.rnd(1, n - len), j = rng.rnd(n);
            if (j >= i - 1 && j < i + len)
                continue;
            double d = s.d_move(i, len, j);
            if (d <= 0 || rng.rnd01() < exp(-d / T))
            {
                s.do_move(i, len, j);
                s.cur += d;
            }
        }
        if (s.cur < best)
        {
            best = s.cur;
            bp = s.p;
        }
    }
    s.p = bp;
    s.cur = s.calc();
    return s;
}
```

コードの説明。

- `Tour`：解（`p`）と今のコスト（`cur`）を持つ。`D(a, b)` が点 a と点 b の距離、`calc()` が全部を計算し直した長さ（最初と、確認用）。自分の問題にするには `D` を差し替える（距離の表を先に作っておくと速い）。
- `around(i)`：i 番目の前後の辺2本の長さ。
- `d_swap(i, j)`：入れ替えの差分。入れ替える前に周りを測り、入れ替えて測り、戻して差を返す。i と j が隣どうしだと間の辺を2回数えるが、前後で同じ長さなので打ち消し合う。
- `d_rev(l, r)`：`p[l..r)` を反転したときの差分。区間の外側の点 a・e と、区間の両端 b・c について、辺 a–b、c–e が a–c、b–e に替わる。区間が全体（長さ n）だと式が壊れるので、長さ n−1 までにする。
- `d_move(i, len, j)`：`p[i..i+len)` を抜いて、元の j 番目と j+1 番目の間へ向きを変えずに入れたときの差分。`do_move` は `rotate` で配列を書き換える。i は 1 以上（0 番目は動かさない。輪なので損はない）、j は区間の中と直前（`i - 1`）を除く。
- `sa_perm`：焼きなまし本体。`tl` は終わる時刻（ms。`timer.ms()` と比べる）、`t0`・`t1` は始めと終わりの温度、`pr` は入れ替え・反転・移動を選ぶ割合。256 回に1回だけ時計を見て温度を下げる。
- 各近傍は「場所を乱数で選ぶ → 無効なら `continue` → 差分 `d` → 採用なら書き換えて `cur += d`」の同じ形。近傍を足すときはこの形の枝を1つ足す。
- 最良の解 `bp` を覚えておき、最後に戻す。`cur` は足し引きの誤差がたまるので、最後に `calc()` で計算し直す。
- 輪でなく「始点が決まった道」なら、`% n` でつないでいる辺（最後から最初へ）を数えないようにし、0 番目を動かさない（入れ替えと反転の `l`、`i`、`j` を 1 以上から選ぶ）。

## 実測

ランダムな点（座標 0〜999）、0.5 秒、乱数の種5個の平均、`-O2`。温度は n = 200 で 50 → 0.5、n = 1000 で 20 → 0.5。値は道順の長さ（小さいほど良い）。

| 近傍の割合（入れ替え/反転/移動） | n = 200 | n = 1000 |
|---|---|---|
| 入れ替えだけ | 16748 | 98002 |
| 反転だけ | 10904 | 27026 |
| 移動だけ | 11550 | 38375 |
| 10/60/30 | 10819 | 26418 |
| 0/60/40 | 10968 | 26493 |

道順では入れ替えだけが大きく負ける（辺が4本変わり、変化が大きすぎる）。反転が主力で、移動を混ぜると少し良くなる。

## 落とし穴

- 入れ替えの差分を式で書いて、隣どうし（`j == i + 1`、輪なら 0 と n−1 も）の場合を忘れる。雛形のように「変えて測って戻す」にするか、隣どうしを引いたら `continue`。
- 反転・移動は配列の書き換えが O(長さ)。n が大きいとき、遠い2点を選ぶ反転は遅く、採用もされにくい。相手を近い点から選ぶ（[近傍の混ぜ方](nb_select.md)）。
- 「x は今どこにあるか」を引きたいときは、位置の配列 `pos[p[i]] = i` を一緒に持ち、書き換えのたびに直す。直し忘れが多いので、手元では時々全部作り直して比べる。
- `cur` を実数で足し引きすると誤差がたまる。距離を整数（四捨五入）で持てる問題なら `ll` にする。

## 使われた過去問

- [AHC004](../problems/ahc004.md)：断片を置く順番と向きを解にする
- [AHC028](../problems/ahc028.md)：単語を並べる順番の焼きなまし
- [AHC050](../problems/ahc050.md)：貪欲で作った岩を置く順番を、最後に直接いじる

## 関連

- [2-opt](tsp_2opt.md)、[Or-opt](or_opt.md)、[挿入で道順を作る](route_insert.md)：道順に絞った話。
- [差分計算](diff_calc.md)、[元に戻す](undo.md)。
- [近傍の混ぜ方](nb_select.md)、[焼きなましの進め方](../guide/sa.md)。
- 解の形が違うとき: [割り当て](nb_assign.md)、[選ぶ・選ばない](nb_subset.md)、[マス目](nb_grid.md)、[長方形・区間](nb_rect.md)、[操作列](nb_seq.md)。
