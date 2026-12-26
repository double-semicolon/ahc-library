---
title: 乱数を入れて繰り返す貪欲
area: greedy
words: [乱択貪欲, ランダム貪欲, 貪欲を繰り返す, 時間いっぱい繰り返す, 最良を取る, 評価値に乱数を掛ける, 上位k個から選ぶ, 重みを乱数で振る, GRASP, randomized greedy, 多スタート, 初期解をたくさん作る]
---

# 乱数を入れて繰り返す貪欲

貪欲は一瞬で終わるので、時間が余る。評価値に乱数を少し混ぜて、毎回少しずつ違う解を作り、時間いっぱい繰り返して一番良いものを出す。貪欲が書けていれば 10 行で足せる。

## 使う場面

- [評価値つきの貪欲](greedy_eval.md) が書けて、1 回が制限時間よりずっと短い（1000 回以上回せる）。
- 焼きなましの近傍（解を少し変える操作）が作りにくい問題。作り直すほうが簡単なとき。
- 焼きなましが書けるなら、ふつうはそちらが強い。その場合も、これで作った解を初期解にできる。

## やり方

乱数の入れ方は 3 つ。上から順に試す。

1. 評価値に乱数を掛ける。`評価値 × (1 − w 〜 1 + w の乱数)`。w は 0.1〜0.5。評価値が近い手どうしだけ順位が入れ替わるので、悪い手は選ばれにくい。
2. 上位 k 個から等しい確率で選ぶ。評価値が負になる式でも使える。ただし 2 位と 1 位の差が大きくても選んでしまう。
3. 評価値の式の重み（足す割合、べき）を、1 回ごとに乱数で決める。式に数字が入っているときに使う。良かった重みを記録すれば、パラメータ調整にもなる。

1 回目は必ず乱数なしの貪欲にする（乱数入りが全部悪くても、元より下がらない）。

## 雛形

題材は [評価値つきの貪欲](greedy_eval.md) と同じ（平面の点を、距離の上限の中で回って得点を集める）。先頭のブロックは同じ中身。

```cpp
struct Orie
{
    ll n;
    vector<double> x, y;
    vll v;
    double sx, sy, lim;
    double dist(double ax, double ay, ll i) const { return hypot(ax - x[i], ay - y[i]); }
};

struct Walk
{
    double cx, cy, used = 0;
    ll score = 0;
    vb done;
    vll ord;
    Walk(const Orie &p) : cx(p.sx), cy(p.sy), done(p.n) {}
    bool can(const Orie &p, ll i) const { return !done[i] && used + p.dist(cx, cy, i) <= p.lim; }
    void go(const Orie &p, ll i)
    {
        used += p.dist(cx, cy, i);
        cx = p.x[i], cy = p.y[i];
        done[i] = true;
        score += p.v[i];
        ord.pub(i);
    }
};

template <class F> ll pick(const Orie &p, const Walk &w, F eval)
{
    ll b = -1;
    double be = -1e18;
    rep(i, p.n) if (w.can(p, i))
    {
        double e = eval(w, i);
        if (e > be)
            be = e, b = i;
    }
    return b;
}

template <class F> Walk greedy(const Orie &p, F eval)
{
    Walk w(p);
    while (true)
    {
        ll i = pick(p, w, eval);
        if (i < 0)
            break;
        w.go(p, i);
    }
    return w;
}
```

評価値に乱数を掛けて繰り返す。

```cpp
template <class F> Walk greedy_noise(const Orie &p, F eval, double wd, ll maxit, double tl)
{
    Walk best = greedy(p, eval);
    for (ll it = 1; it < maxit && timer.ms() < tl; it++)
    {
        Walk w = greedy(p, [&](const Walk &s, ll i) { return eval(s, i) * (1 + wd * (2 * rng.rnd01() - 1)); });
        if (w.score > best.score)
            best = w;
    }
    return best;
}
```

コードの説明。

- `greedy(p, eval)`：先頭のブロックの関数。`eval(w, i)` が最大の手を打ち続ける。
- `greedy_noise` の最初の行：乱数なしの貪欲を 1 回やって `best` に入れる。
- `for`：回数が `maxit` に届くか、`timer.ms()`（開始からのミリ秒）が `tl` を超えるまで繰り返す。提出では `maxit` を大きな数（`INF`）にして、`tl` に制限時間の 9 割くらいを渡す。
- 中の `greedy(...)`：元の評価値に `1 − wd` 〜 `1 + wd` の乱数を掛けたものを評価値として渡す。`rng.rnd01()` は 0 以上 1 未満の乱数。
- 評価値が負になる式では、掛け算だと順位が逆に動く。そのときは足し算（`eval + wd × 乱数`）にするか、下の上位 k 個の形を使う。
- 問題に合わせて変えるのは、`Walk` の比べ方（`w.score > best.score`）だけ。

上位 k 個から選ぶ形。

```cpp
template <class F> Walk greedy_topk(const Orie &p, F eval, ll k, ll maxit, double tl)
{
    Walk best = greedy(p, eval);
    vector<pair<double, ll>> c;
    for (ll it = 1; it < maxit && timer.ms() < tl; it++)
    {
        Walk w(p);
        while (true)
        {
            c.clear();
            rep(i, p.n) if (w.can(p, i)) c.pub({-eval(w, i), i});
            if (c.empty())
                break;
            ll m = min<ll>(k, c.size());
            partial_sort(c.begin(), c.begin() + m, c.end());
            w.go(p, c[rng.rnd(m)].se);
        }
        if (w.score > best.score)
            best = w;
    }
    return best;
}
```

- `c`：打てる手の（評価値のマイナス、手の番号）。マイナスにするのは、小さい順に並べると評価値の大きい順になるから。
- `partial_sort`：先頭 m 個だけを正しく並べる。全部を並べるより速い。
- `c[rng.rnd(m)].se`：上位 m 個から 1 つ選ぶ。`rng.rnd(m)` は 0 以上 m 未満の乱数。

重みを乱数で振る形（3 つ目）は、繰り返しの中で重みを決めてから貪欲を呼ぶだけ。

```c++
double c = rng.rnd01() * 0.3;
Walk w = greedy(p, [&](const Walk &s, ll i) { return ev_dens(p, s, i, c, 100); });
```

## 実測

n = 200、`lim` = 3000、30 ケースの平均。元の評価値は得点 ÷ 距離（1 回だけなら 3272.7）。

| 入れ方 | 100 回 | 1000 回 |
|---|---|---|
| 乱数を掛ける w = 0.1 | 3585.9 | 3646.4 |
| 乱数を掛ける w = 0.3 | 3612.0 | 3686.2 |
| 乱数を掛ける w = 0.5 | 3501.2 | 3603.6 |
| 乱数を掛ける w = 0.9 | 3364.5 | 3431.1 |
| 上位 2 個から選ぶ | 3357.8 | 3413.8 |
| 上位 3 個から選ぶ | 3285.9 | 3290.0 |

- 100 回（30 ms）で +10%、1000 回（300 ms）で +13%。回数を 10 倍にしても +2% なので、早めに頭打ちになる。
- 乱数は小さめが良い（w = 0.3）。大きすぎると 1 回ごとの解が悪くなり、良い解に当たらない。
- この題材では「上位 k 個から」は弱い。1 位と 2 位の差が大きい場面でも半分の確率で 2 位を選んでしまうため。

## 落とし穴

- 乱数の幅 w は問題ごとに違う。0.1、0.3、0.5 を必ず比べる。
- 何回まわったかを標準エラーに出す。100 回未満しか回らないなら、貪欲を速くするか、[数手先まで読む](lookahead.md) に時間を使う。
- 頭打ちになったら、作り直しではなく、一番良い解を少しずつ直す方法（[山登り](hill_climb.md)、[焼きなまし](sa_basic.md)、[一部を壊して作り直す](lns.md)）に進む。

## 使われた過去問

- [AHC019](../problems/ahc019.md)：乱択貪欲の構築をくり返す
- [AHC042](../problems/ahc042.md)：乱数入りのルールベースを 10 万回
- [AHC050](../problems/ahc050.md)：乱数を変えた貪欲を時間いっぱいやり直す
- [AHC075](../problems/ahc075.md)：乱択の繰り返し

## 関連

- [貪欲・構築の進め方](../guide/greedy.md)
- [初期解を変えて何度もやる](multi_start.md)
