---
title: 差分更新型ビームサーチ
area: beam
words: [差分更新ビーム, ビームサーチ, 状態をコピーしない, 進める 戻す, undo, 巻き戻し, 盤面が大きい, コピーが重い, ビームが遅い, ビーム幅を増やしたい, オイラーツアー, beam search]
---

# 差分更新型ビームサーチ

ビームサーチで、残す状態を w 個コピーして持つ代わりに、状態を1つだけ持ち「進める・戻す」で行き来する形。状態が大きい問題で、同じ時間に入る幅が何倍にもなる。

## 使う場面

- [普通のビーム](beam_basic.md) が動いていて、時間の大半が状態のコピーになっている（状態が数 KB 以上。大きな盤面、長い配列）。
- 1手で変わるのが状態のごく一部で、元に戻す処理が書ける。
- 使わなくてよい場面: 状態が 1〜2 KB 以下（コピーのほうが速いことが多い）、1手で状態の大部分が変わる（戻すのに結局全部の保存が要る）。

## やり方

考え方: 残っている w 個の状態は、最初の状態から操作をたどった「木」の葉になっている。隣の葉へ行くには、分かれ目まで戻って（undo）、別の枝を進む（apply）だけでよい。木を端から順にたどれば、状態は1つで全部の葉を回れる。

1. 普通のビームと同じ `apply` と `cands` を書く（すでにあるならそのまま）。
2. `undo(a)` を足す。`apply(a)` の直前に完全に戻す。戻すのに要る値（消した点など）は、操作 `Act` の中に `cands` の時点で入れておく。
3. `Beam` を `BeamDiff` に替える。

## 雛形

題材は [普通のビームの雛形](beam_basic.md) と同じ（30×30 のマス目を 300 回動いて点を集める）。違うのは `undo` と、最後の `solve` だけ。

```cpp
#include "beam/beam_diff.h"

const int GN = 30;
int gv[GN][GN];
ull zb[GN][GN], zp[GN][GN];
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

struct Act {
    int d;
    int g;
};

struct State {
    short b[GN][GN];
    int r, c;
    ll sc;
    ull hv;
    void init(int r0, int c0) {
        rep(i, GN) rep(j, GN) b[i][j] = gv[i][j];
        r = r0, c = c0, sc = 0, hv = 0;
        b[r][c] = 0;
    }
    void apply(const Act& a) {
        r += DR[a.d], c += DC[a.d];
        sc += a.g;
        if (a.g) b[r][c] = 0, hv ^= zb[r][c];
    }
    void undo(const Act& a) {
        if (a.g) b[r][c] = a.g, hv ^= zb[r][c];
        sc -= a.g;
        r -= DR[a.d], c -= DC[a.d];
    }
    template <class F>
    void cands(F f) {
        rep(d, 4) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= GN || nc < 0 || nc >= GN) continue;
            int g = b[nr][nc];
            f(Act{(int)d, g}, sc + g, hv ^ (g ? zb[nr][nc] : 0) ^ zp[nr][nc]);
        }
    }
};

vector<Act> solve(ll turns, ll w) {
    State s;
    s.init(GN / 2, GN / 2);
    BeamDiff<State, Act> bm;
    return bm.run(s, turns, w);
}
```

コードの説明

- `apply`、`cands`、`Act`、`State` は [普通のビームの雛形](beam_basic.md) と同じ（`b` が盤面、`sc` が点、`hv` が取ったマスのハッシュ、`Act` の `g` がその手でもらう点）。
- `undo(a)`: `apply(a)` の逆を、逆の順にやる。マスの点を `a.g` に戻し、ハッシュを戻し、点を引き、位置を戻す。`a.g` が操作に入っているので、何を戻すかが分かる。
- `BeamDiff<State, Act> bm; bm.run(s, ターン数, 幅)`: 部品 [beam_diff.h](../src/beam/beam_diff.md) の呼び出し。`s` を書き換えながら木をたどり、葉に着くたびに `cands` を呼んで候補を集め、上位 w 個を残す。返り値は一番よい操作列。`run` のあとの `s` は最後の状態ではないので、要るなら `init` し直して操作列を `apply` する。

自分の問題にするには

- 普通のビームから来たなら、`undo` を書いて `Beam` → `BeamDiff`、`bm.run(s, ...)` の `s` を変数にするだけ。
- 戻すのに要る値が多いとき（1手で何マスも変わる）は、状態の中に `vector` を1本持ち、`apply` で「場所と元の値」を積んで、`undo` で積んだ分を下ろして戻す。

## 実測

10 ケースの平均、300 ターン、`-O2`、手元の PC。スコアは2つの型で完全に同じ。

| 盤面 | 状態の大きさ | 幅 | コピーする型 | 差分更新型 |
|---|---|---|---|---|
| 30×30 | 1.8 KB | 100 | 6.5 ms | 10.5 ms |
| 30×30 | 1.8 KB | 1000 | 64 ms | 81 ms |
| 30×30 | 1.8 KB | 10000 | 4487 ms | 2174 ms |
| 100×100 | 20 KB | 1000 | 1346 ms | 111 ms |
| 100×100 | 20 KB | 3000 | 3900 ms | 965 ms |

- 差分更新型の時間は状態の大きさにほとんどよらない（1.8 KB で 81 ms、20 KB で 111 ms）。コピーする型は状態の大きさに比例して遅くなる。
- 状態が小さいうちはコピーする型のほうが速い。差分更新型は、1ターンに葉1つあたり 5〜8 回ずつの apply と undo をしていた（木をたどる分）。

## 落とし穴

- `undo` の戻し忘れ（ハッシュ、評価用の合計など）。操作列を最初の状態に当て直したスコアと、探索中の評価値が合うかを必ず確かめる。
- `cands` の中で状態を書き換えたら、返る前に戻す。
- 残っている状態そのものは取り出せない（評価値 `bm.ev[i]` と操作列 `bm.path(i)` だけ）。

## 使われた過去問

- [AHC066](../problems/ahc066.md)：操作列を1手ずつ伸ばす差分更新のビームサーチ
- [AHC070](../problems/ahc070.md)：3択の列を差分更新のビームサーチ

## 関連

- 部品: [beam_diff.h](../src/beam/beam_diff.md)、[コピーする型](../src/beam/beam.md)
- [戻せる形で持つ](undo.md)、[高速化](../guide/speed.md)、[進め方](../guide/beam.md)
