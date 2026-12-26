---
title: 数手先まで貪欲で進めて一手を決める（先読み）
area: greedy
words: [先読み, 先読み貪欲, lookahead, 数手先, 最後まで進めてみる, ロールアウト, rollout, 貪欲の改良, 一手ごとにシミュレーション, 試しに打ってみる, 候補を絞る]
---

# 数手先まで貪欲で進めて一手を決める（先読み）

次の一手の候補それぞれについて、「その手を打ったあと、貪欲で先まで進めたらどうなるか」を実際にやってみて、結果が一番良かった候補を打つ。評価値の式では見えない「後で困る手」を避けられる。

## 使う場面

- [評価値つきの貪欲](greedy_eval.md) が書けている。1 回の貪欲が速く、（手数 × 候補数）回くり返しても時間に収まる。
- 目先の評価値は良いが、後で行き詰まる手がある問題。
- 先がランダムな問題では、進め方を何回か変えて平均を取る [プレイアウト](playout.md) にする。
- 候補を 1 つに決めず、良い状態をいくつも残して進めたいなら [ビームサーチ](beam_basic.md)。

## やり方

1. 今の状態で打てる手を、評価値の良い順に k 個だけ選ぶ（全部を試すと遅い）。
2. 各候補について、状態をコピーして、その手を打ち、続きを貪欲で進める。
   - 最後まで進める：結果は最終スコアそのものなので、比べ方に迷わない。まずこれ。
   - d 手だけ進める：速いが、途中の状態どうしを比べる式が要る（得点 ÷ 使ったコスト、など）。式が悪いと逆効果。
3. 結果が一番良かった候補を、本当に打つ。1 に戻る。

1 手決めるのに貪欲を k 回やるので、全体の時間は貪欲 1 回の（手数 × k）倍くらい。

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

先読み。

```cpp
template <class F, class G> Walk look(const Orie &p, F eval, G fin, ll k, ll dep)
{
    Walk w(p);
    vector<pair<double, ll>> c;
    while (true)
    {
        c.clear();
        rep(i, p.n) if (w.can(p, i)) c.pub({-eval(w, i), i});
        if (c.empty())
            break;
        ll m = min<ll>(k, c.size());
        partial_sort(c.begin(), c.begin() + m, c.end());
        ll b = -1;
        double be = -1e18;
        rep(j, m)
        {
            Walk t = w;
            t.go(p, c[j].se);
            rep(s, dep)
            {
                ll i = pick(p, t, eval);
                if (i < 0)
                    break;
                t.go(p, i);
            }
            double e = fin(t);
            if (e > be)
                be = e, b = c[j].se;
        }
        w.go(p, b);
    }
    return w;
}
```

コードの説明。

- `eval(w, i)`：状態 `w` で手 `i` を打つ良さ。候補を絞るのにも、続きの貪欲にも使う。
- `fin(t)`：進めてみた先の状態 `t` の良さ。最後まで進めるなら `[](const Walk &t) { return (double)t.score; }`。
- `k`：試す候補の数。`dep`：続きを貪欲で進める手数。最後まで進めるなら大きな数（`1e9`）。
- `c`：打てる手の（評価値のマイナス、手の番号）。`partial_sort` で評価値の良い順に先頭 m 個を並べる。
- `Walk t = w;`：状態をコピー。`t.go(p, c[j].se)` で候補の手を打ち、`rep(s, dep)` の中で `pick`（評価値が最大の手）→ `go` を繰り返す。
- `fin(t)` が最大だった候補 `b` を、本物の状態 `w` に打つ。
- 問題に合わせて変えるのは、`Walk`（状態）と `fin`。状態のコピーが重い問題では、コピーをやめて「打つ → 進める → 元に戻す」にする（[元に戻す](undo.md)）。
- 呼び出しは `look(p, ratio, [](const Walk &t) { return (double)t.score; }, 3, 1e9)`。`ratio` は `[&](const Walk &w, ll i) { return p.v[i] / (p.dist(w.cx, w.cy, i) + 1); }`。

## 実測

n = 200、`lim` = 3000、30 ケースの平均。評価値は得点 ÷ 距離。貪欲 1 回は 3272.7（0.3 ms）。

| 進め方 | k = 3 | k = 10 | k = 30 |
|---|---|---|---|
| 最後まで進めて最終スコアで比べる | 3636.7（21 ms） | 3648.3（65 ms） | 3629.0（181 ms） |
| 1 手だけ進めて、得点 ÷ 使った距離で比べる | 3330.3（1.3 ms） | 3386.0（3.6 ms） | 3331.6（10 ms） |
| 3 手進めて、同上 | 3388.0（3.0 ms） | 3383.1（8.9 ms） | 3334.5（25 ms） |
| 10 手進めて、同上 | 3390.9（7.4 ms） | 3285.0（24 ms） | 3223.6（69 ms） |

- 最後まで進める形は、候補 3 個で +11%。候補を 10、30 に増やしても変わらない。候補は少なくてよい。
- 途中で止めて式で比べる形は +2〜4% どまりで、候補や手数を増やすと下がることもある。比べる式（得点 ÷ 使った距離）が、最終スコアとずれているため。
- [乱数を入れて 100 回繰り返す貪欲](greedy_random.md)（3612、30 ms）と、最後まで進める先読み k = 3（3637、21 ms）は同じくらい。両方を合わせる（先読みの候補選びに乱数を入れて繰り返す）こともできる。

## 落とし穴

- 最後まで進める形は、手数が多いと（手数）² に比例して遅くなる。手数 1000 を超えるなら、d 手で止めるか、数手に 1 回だけ先読みする。
- 途中で止めるときの `fin` は、使ったコストが違う状態どうしを比べることになる。得点だけで比べると「コストをたくさん使った候補」が勝ってしまう。
- 続きの貪欲と同じ評価値で候補を絞ると、1 位の候補の結果は「先読みなしの貪欲」と同じになる。だから先読みの結果は、元の貪欲より悪くならないように見えるが、毎手で選び直すので、最終結果が元より悪くなるケースもある。元の貪欲の解も作っておき、良いほうを出す。

## 使われた過去問

- [AHC029](../problems/ahc029.md)：上位の手だけ数ターン先まで試し打ち
- [AHC070](../problems/ahc070.md)：状態を圧縮した短い先読みの DP

## 関連

- [貪欲・構築の進め方](../guide/greedy.md)
- [小さい部分を全探索する](dfs_prune.md)：数手先を貪欲ではなく全部読む
- [モンテカルロ木探索](mcts.md)
