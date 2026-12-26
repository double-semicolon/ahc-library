---
title: 評価値で次の一手を選ぶ貪欲
area: greedy
words: [貪欲, greedy, 評価値, 次の一手, 得点÷コスト, 効率の良い順, 近い順, 最近傍, 構築, 初期解, コスパ, 価値を距離で割る, 将来の邪魔にならない, 制限内でできるだけ多く]
---

# 評価値で次の一手を選ぶ貪欲

今打てる手それぞれに「良さ」の数字（評価値）を付け、一番大きい手を打つ。これを打てる手がなくなるまで繰り返す。評価値の式を変えるだけで強さが大きく変わる。

## 使う場面

- 解を「1手ずつ足していく」形で作れる（次に行く点、次に置く物、次にやる仕事）。
- 最初の提出、焼きなましの初期解、ビームサーチの評価、プレイアウトの方策。どれもまずこれを書く。
- 1手打つと後戻りできず、後の手に強く響く問題では、これだけでは弱い。[数手先まで読む](lookahead.md) か [ビームサーチ](beam_basic.md) に進む。

## やり方

1. 状態（今どこにいて、何が済んでいるか）と、「この手は打てるか」`can`、「打つ」`go` を書く。
2. 評価値の式を書く。下の順に試す。
   - 近さ・安さだけ（コストが小さい順）。
   - 得点 ÷ コスト。制限（時間、距離、容量）の中で得点を集める問題は、まずこれ。
   - 将来の分を足す。「その手を打ったあと、近くにまだ取れる得点がどれだけ残っているか」を少し足す。逆に「その手で他の手が打てなくなる分」を引く。
3. 式を変えるたびに、同じ入力（30 個以上）で平均スコアを比べる。1 ケースだけで決めない。
4. 式の中の数字（足す割合など）は 3 通りくらい試して決める。

## 雛形

題材: 平面に点が n 個あり、点 i に行くと得点 `v[i]`。出発点から、移動距離の合計が `lim` 以下のあいだ好きな順に回り、得点の合計を最大にする。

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

コードの説明。

- `Orie`：入力。点の座標 `x, y`、得点 `v`、出発点 `sx, sy`、距離の上限 `lim`。自分の問題の入力に置き換える。
- `Walk`：作りかけの解。今いる場所 `cx, cy`、使った距離 `used`、得点 `score`、行った点の印 `done`、行った順 `ord`。
- `can(p, i)`：点 i へ行けるか（まだ行っていない、行っても上限を超えない）。自分の問題の「打てる手か」に書き換える。
- `go(p, i)`：点 i へ行く。状態を全部ここで更新する。
- `pick(p, w, eval)`：打てる手の中で `eval(w, i)` が最大の手を返す。打てる手がなければ -1。
- `greedy(p, eval)`：打てる手がなくなるまで `pick` して `go`。`eval` を渡し替えるだけで、別の貪欲になる。
- 問題に合わせて変えるのは `Orie`、`Walk` の中身と `can`、`go`。`pick` と `greedy` は「手の番号が 0 以上 n 未満」ならそのまま使える。

評価値の例。上の雛形に続けて書く。

```cpp
double ev_near(const Orie &p, const Walk &w, ll i) { return -p.dist(w.cx, w.cy, i); }

double ev_val(const Orie &p, const Walk &w, ll i) { return p.v[i]; }

double ev_ratio(const Orie &p, const Walk &w, ll i) { return p.v[i] / (p.dist(w.cx, w.cy, i) + 1); }

double ev_dens(const Orie &p, const Walk &w, ll i, double c, double r)
{
    double s = p.v[i];
    rep(j, p.n) if (!w.done[j] && j != i && p.dist(p.x[i], p.y[i], j) < r) s += c * p.v[j];
    return s / (p.dist(w.cx, w.cy, i) + 1);
}
```

- `ev_near`：近い順。距離にマイナスを付けて「大きいほど良い」にそろえる。
- `ev_val`：得点の大きい順。
- `ev_ratio`：得点 ÷ 距離。`+ 1` は 0 で割らないため。
- `ev_dens`：点 i の得点に、i から半径 `r` 以内にある未訪問の点の得点の `c` 倍を足してから、距離で割る。行った先でまた稼げる点を高く見る。
- 呼び出しは `greedy(p, [&](const Walk &w, ll i) { return ev_ratio(p, w, i); })`。

## 実測

n = 200、座標 0〜999、得点 1〜100、出発点 (500, 500)、`lim` = 3000。30 ケースの平均（`-O2`）。

| 評価値 | 平均スコア | 近い順を 100 として | 1 回の時間 |
|---|---|---|---|
| 得点の大きい順 `ev_val` | 729.2 | 24 | 0.03 ms |
| 近い順 `ev_near` | 2979.4 | 100 | 0.3 ms |
| 得点 ÷ 距離 `ev_ratio` | 3272.7 | 110 | 0.3 ms |
| 周りの得点も足す `ev_dens`（c = 0.1、r = 100） | 3394.4 | 114 | 25 ms |
| 同（c = 0.3、r = 100） | 3315.2 | 111 | 27 ms |
| 同（c = 1.0、r = 100） | 2846.1 | 96 | 25 ms |
| 同（c = 0.1、r = 50） | 3288.3 | 110 | 22 ms |
| 同（c = 0.1、r = 200） | 3273.0 | 110 | 30 ms |

- コストを見ない式（得点だけ）は大きく負ける。制限のある問題では、必ずコストで割る。
- 将来の分は「少し」足すと効く（c = 0.1 で +4%）。足しすぎると元より悪い（c = 1.0 で −13%）。
- `ev_dens` は毎回周りを全部数えるので 80 倍遅い。繰り返し回す使い方（[乱数を入れて繰り返す](greedy_random.md)）では、同じ時間で回せる回数が減る。速い式で 1000 回繰り返すと 3686 で、こちらのほうが高い。

## 落とし穴

- 評価値は「大きいほど良い」か「小さいほど良い」かを全部の式でそろえる。混ぜると符号を間違える。
- 0 で割る。距離やコストが 0 になりうるなら、分母に小さい数を足す。
- 終わり方。「打てる手がない」で止まるとき、戻る必要がある問題（出発点に戻る、など）では、`can` に「行ったあと戻れるか」を入れる。
- 貪欲の最後のほうは選べる手が少なく、悪い手を打ちやすい。後ろのほうだけ [全探索](dfs_prune.md) や焼きなましで直すと伸びる。

## 使われた過去問

- [AHC026](../problems/ahc026.md)：山の中の最小の番号が一番大きい山へどかす
- [AHC029](../problems/ahc029.md)：すべてを所持金に換算した評価で貪欲
- [AHC035](../problems/ahc035.md)：種と隣どうしの組に点をつけて配置
- [AHC069](../problems/ahc069.md)：置き場所を、空きマスの将来の価値で評価
- [AHC021](../problems/ahc021.md)：大きいほうと入れ替える規則の貪欲

## 関連

- [貪欲・構築の進め方](../guide/greedy.md)：この後どう強くするかの順番
- [乱数を入れて繰り返す貪欲](greedy_random.md)、[数手先まで読む](lookahead.md)
- [評価関数の作り方](../guide/eval.md)
