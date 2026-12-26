---
title: 大枠を先に決めて細部を後で詰める（二段階）
area: greedy
words: [二段階, 二段, 大枠, 細部, 分けて解く, 分割, 小さく分ける, 組に分ける, グループ分け, クラスタリング, k-means, 地域で分ける, 角度で分ける, 粗い解, 粗い評価, 先に割り当て後で順番, 複数の車, 複数台, 一番長い道のりを最小, 階層, 分割統治, cluster first route second, two stage]
---

# 大枠を先に決めて細部を後で詰める（二段階）

決めることが多すぎる問題を、「大きな決めごと（どれをどの組に入れるか、どの地域をいつやるか）」と「細かい決めごと（組の中の順番、正確な位置）」の二段に分ける。先に大枠を粗く決め、細部は組ごとに小さな問題として解き、最後に組をまたぐ直しを入れる。

## 使う場面

- 解が「割り当て＋順番」「どこに置くか＋どう繋ぐか」のように、二つの決めごとの組になっている。例: 複数の車で点を回る（どの車がどの点か＋回る順）、複数の作業者に仕事を配る（誰がやるか＋いつやるか）、領域を分ける（だいたいの場所＋正確な境界）。
- 全部をいっぺんに貪欲で決めると、後半で「遠くに残った点を拾いに行く」ような無駄が出る。
- N が大きくて、全体を一度に焼きなますと反復が足りない。分ければ、小さい問題を何個か解くだけになる。
- 使わないほうがよい場面: 大枠と細部が強く絡んでいて、細部を作ってみないと大枠の良し悪しが分からないとき。その場合は、細部を速い貪欲で作って大枠を評価する（[解の一部を決めると残りが最適に解ける形](partial_dp.md)）か、最初から全体を [焼きなまし](sa_basic.md) する。

## やり方

1. **分け方を探す。** 「これが決まれば、残りは独立な小さい問題になる」という切り口を探す。
   - 場所で分ける: 近い点どうしを同じ組に（角度で等分、格子で区切る、k-means）。
   - 時間で分ける: 前半は集める・後半は配る、ターンを区切って区間ごとに目標を決める。
   - 種類で分ける: 大きい物を先に置いてから小さい物で隙間を埋める、色ごと・目的地ごとに処理する。
2. **大枠は粗い評価で決める。** この段階では細部を作らない。組の点の個数、重心までの距離の合計、面積、合計の重さ、のような、すぐ計算できる値で良し悪しを見る。粗い評価は速いので、何通りも試せる。
3. **細部は組ごとに解く。** 各組は小さいので、貪欲（最近傍法など）で作って、山登りや 2-opt で直す。組が独立なら、時間を組の数で割って配る。
4. **組をまたぐ直しを入れる。** 大枠は粗い評価で決めたので、細部を作ると偏りが見える（ある組だけ長い、など）。一番悪い組から隣の組へ1個移す、のような直しを入れる。
5. **大枠を何通りか試す。** 大枠が悪いと、細部をどれだけ詰めても取り返せない。分け方を少しずつ変えて（切り始める角度、組の数、乱数の種）それぞれ細部まで作り、本当のスコアで一番良いものを取る。

## 雛形

題材: 平面に点が N 個、車が K 台。全部の車が拠点 `dep` から出て拠点に戻る。全部の点をどれかの車が1回ずつ回る。一番長い車の道のりを最小にする。

まず、二段の基本形。拠点から見た角度で K 組に等分し（大枠）、組ごとに「一番近い点へ行く」で順番を作って 2-opt で直す（細部）。

```cpp
struct Pt
{
    ll x, y;
};
double dis(Pt a, Pt b) { return hypot((double)(a.x - b.x), (double)(a.y - b.y)); }
double route_len(const vector<Pt> &p, Pt dep, const vll &r)
{
    if (r.empty())
        return 0;
    double s = dis(dep, p[r[0]]) + dis(p[r.back()], dep);
    rep(i, r.size() - 1) s += dis(p[r[i]], p[r[i + 1]]);
    return s;
}
vvll split_angle(const vector<Pt> &p, Pt dep, ll k, double off)
{
    ll n = p.size();
    vector<pair<double, ll>> a(n);
    rep(i, n)
    {
        double t = atan2((double)(p[i].y - dep.y), (double)(p[i].x - dep.x)) - off;
        while (t < 0)
            t += 2 * acos(-1.0);
        a[i] = {t, i};
    }
    sort(all(a));
    vvll g(k);
    rep(i, n) g[i * k / n].pub(a[i].se);
    return g;
}
vll nn_order(const vector<Pt> &p, Pt dep, vll g)
{
    vll r;
    Pt cur = dep;
    while (!g.empty())
    {
        ll b = 0;
        rep(i, g.size()) if (dis(cur, p[g[i]]) < dis(cur, p[g[b]])) b = i;
        r.pub(g[b]);
        cur = p[g[b]];
        g[b] = g.back();
        g.pob();
    }
    return r;
}
void two_opt(const vector<Pt> &p, Pt dep, vll &r)
{
    ll m = r.size();
    auto at = [&](ll i) { return i < 0 || i >= m ? dep : p[r[i]]; };
    bool upd = true;
    while (upd)
    {
        upd = false;
        rep(i, m) rep(j, i + 1, m)
        {
            double d = dis(at(i - 1), at(j)) + dis(at(i), at(j + 1)) - dis(at(i - 1), at(i)) - dis(at(j), at(j + 1));
            if (d < -1e-9)
            {
                reverse(r.begin() + i, r.begin() + j + 1);
                upd = true;
            }
        }
    }
}
vvll solve_two_stage(const vector<Pt> &p, Pt dep, ll k, double off)
{
    vvll g = split_angle(p, dep, k, off);
    rep(c, k)
    {
        g[c] = nn_order(p, dep, g[c]);
        two_opt(p, dep, g[c]);
    }
    return g;
}
```

コードの説明。

- `Pt`、`dis`：点と、2点の距離。マス目の問題なら `dis` を `abs(a.x - b.x) + abs(a.y - b.y)` に変える。
- `route_len(p, dep, r)`：車1台の道のり。`r` は回る点の番号を順に並べたもの。拠点 → `r[0]` → … → `r` の最後 → 拠点。
- `split_angle(p, dep, k, off)`：**大枠。** 拠点から見た各点の角度を求め、角度の順に並べて、個数が同じになるように k 組に切る。`off` は切り始める角度（ラジアン）。返り値 `g[c]` が、車 c の受け持つ点の番号。ここを変えると別の分け方になる（x 座標で並べて等分、格子で区切る、k-means など）。この段階では道のりを計算していない。「角度が近い点は近くにある」「個数が同じなら道のりもだいたい同じ」という粗い見積もりだけで決めている。
- `nn_order(p, dep, g)`：**細部その1。** 組の中の順番を、今いる場所から一番近い点へ行く、で決める（最近傍法）。組が小さいので、毎回全部の点を見る O(m²) で足りる。
- `two_opt(p, dep, r)`：**細部その2。** 順番の一部 `r[i..j]` を逆向きにすると短くなるなら逆にする、を良くならなくなるまで繰り返す。`at(i)` は i 番目の点で、端の外（-1 と m）は拠点。`d` は逆にしたときの道のりの増減で、変わるのは区間の両端の2本の線だけ。2-opt の詳しい説明と速い版は [2-opt](tsp_2opt.md)。
- `solve_two_stage`：大枠 → 組ごとに細部、の順に呼ぶだけ。返り値 `g[c]` は車 c が回る点の順番。スコアは `route_len(p, dep, g[c])` の最大。

次に、組をまたぐ直しと、大枠を何通りか試す部分。上の雛形の下に続けて貼る。

```cpp
void rebalance(const vector<Pt> &p, Pt dep, vvll &g)
{
    ll k = g.size();
    auto at = [&](ll c, ll i) { return i < 0 || i >= (ll)g[c].size() ? dep : p[g[c][i]]; };
    while (true)
    {
        vector<double> len(k);
        rep(c, k) len[c] = route_len(p, dep, g[c]);
        ll a = maxel(len) - len.begin();
        double best = len[a] - 1e-9;
        ll bi = -1, bc = -1, bj = -1;
        rep(i, g[a].size())
        {
            Pt q = p[g[a][i]];
            double la = len[a] - dis(at(a, i - 1), q) - dis(q, at(a, i + 1)) + dis(at(a, i - 1), at(a, i + 1));
            rep(c, k) if (c != a) rep(j, g[c].size() + 1)
            {
                double lc = len[c] + dis(at(c, j - 1), q) + dis(q, at(c, j)) - dis(at(c, j - 1), at(c, j));
                if (max(la, lc) < best)
                {
                    best = max(la, lc);
                    bi = i;
                    bc = c;
                    bj = j;
                }
            }
        }
        if (bi < 0)
            break;
        ll v = g[a][bi];
        g[a].erase(g[a].begin() + bi);
        g[bc].insert(g[bc].begin() + bj, v);
    }
}
double max_len(const vector<Pt> &p, Pt dep, const vvll &g)
{
    double s = 0;
    for (auto &r : g)
        chmax(s, route_len(p, dep, r));
    return s;
}
vvll solve_multi(const vector<Pt> &p, Pt dep, ll k, ll tries, ll rounds)
{
    vvll bg;
    double bs = 1e18;
    rep(t, tries)
    {
        vvll g = solve_two_stage(p, dep, k, 2 * acos(-1.0) / k * t / tries);
        rep(u, rounds)
        {
            rebalance(p, dep, g);
            rep(c, k) two_opt(p, dep, g[c]);
        }
        double s = max_len(p, dep, g);
        if (s < bs)
        {
            bs = s;
            bg = g;
        }
    }
    return bg;
}
```

コードの説明。

- `rebalance(p, dep, g)`：**組をまたぐ直し。** 一番長い車 `a` の点を1個抜いて、別の車 `c` の順番のどこか（`j` 番目の前）に差し込む。`la` は抜いた後の a の道のり、`lc` は差し込んだ後の c の道のり。どちらも前後の線3本の足し引きだけで出る。`max(la, lc)` が今の最大より小さくなる移し方のうち、一番小さくなるものを実行する。良くなる移し方が無くなったら終わる。1回ごとに一番長い道のりが必ず短くなるので、いつか止まる。
- `max_len`：スコア（一番長い車の道のり）。
- `solve_multi(p, dep, k, tries, rounds)`：切り始める角度を `tries` 通りに変えて、それぞれ細部まで作り、本当のスコアが一番良いものを返す。角度は「1組ぶんの角度（一周 ÷ k）」を `tries` 等分してずらす（それ以上ずらすと同じ分け方に戻る）。`rounds` は「組をまたぐ直し → 組ごとに 2-opt」を繰り返す回数。移すと順番が崩れるので 2-opt をかけ直し、短くなるとまた移せる点が出てくる。
- 自分の問題に合わせて変えるのは3か所。大枠の作り方（`split_angle`）、細部の作り方（`nn_order` と `two_opt`）、組をまたぐ直しで動かすもの（`rebalance` の「1個抜いて別の組に差す」）。提出するコードでは `tries` の代わりに、`timer.ms()` を見て時間いっぱい大枠を変えて試す。

### 大枠の別の作り方（k-means）

角度の代わりに、近い点どうしを k 個のかたまりにまとめる分け方。拠点が無い問題や、点が何か所かに固まっている問題で使う。上の雛形の下に続けて貼り、`split_angle` の代わりに呼ぶ。

```cpp
vvll split_kmeans(const vector<Pt> &p, ll k, ll iters)
{
    ll n = p.size();
    vector<double> cx(k), cy(k);
    rep(c, k)
    {
        ll i = rng.rnd(n);
        cx[c] = p[i].x, cy[c] = p[i].y;
    }
    vll bel(n);
    rep(it, iters)
    {
        rep(i, n)
        {
            double bd = 1e18;
            rep(c, k)
            {
                double d = hypot(p[i].x - cx[c], p[i].y - cy[c]);
                if (d < bd)
                    bd = d, bel[i] = c;
            }
        }
        vector<double> sx(k), sy(k);
        vll cnt(k);
        rep(i, n) sx[bel[i]] += p[i].x, sy[bel[i]] += p[i].y, cnt[bel[i]]++;
        rep(c, k) if (cnt[c]) cx[c] = sx[c] / cnt[c], cy[c] = sy[c] / cnt[c];
    }
    vvll g(k);
    rep(i, n) g[bel[i]].pub(i);
    return g;
}
```

コードの説明。

- `cx[c]`、`cy[c]`：組 c の中心。最初は適当な点を k 個選んで中心にする。
- 繰り返しの中身は2つ。各点を一番近い中心の組に入れる（`bel[i]` が点 i の組）。次に、各中心を、その組の点の平均の位置へ動かす。これを `iters` 回（20 回もあれば、ほぼ動かなくなる）。
- 組の個数は揃わない。最初の中心の選び方（乱数）で結果が変わるので、何回か作って比べる使い方に向く。
- 下の実測のとおり、この題材（拠点が中央、一番長い道のりを最小に）では角度で分けるより悪い。分け方は、スコアの式に合わせて選ぶ。

## 実測

N = 500、K = 5、座標は 0 以上 1000 以下の一様乱数、拠点は (500, 500)。乱数の種を変えた 30 ケースの平均。スコアは一番長い車の道のり（小さいほど良い）。`g++ -std=c++23 -O2`。

| 解き方 | スコアの平均 | 一段の貪欲を 100 としたとき | 1ケースの時間 |
|---|---|---|---|
| 一段の貪欲（毎回、今の道のりが一番短い車を、その車から一番近い未訪問の点へ進める） | 5519 | 100 | 6 ms |
| 二段: 角度で等分 → 組ごとに最近傍法 | 4976 | 90.2 | 1 ms |
| 二段: 上に加えて組ごとに 2-opt（`solve_two_stage`） | 4098 | 74.3 | 21 ms |
| 上に加えて組をまたぐ直しを3回（`solve_multi` で `tries = 1, rounds = 3`） | 3886 | 70.4 | 121 ms |
| 切り始める角度を8通り試して最良（`solve_multi` で `tries = 8, rounds = 3`） | 3820 | 69.2 | 980 ms |
| （大枠を k-means に変える）k-means → 組ごとに最近傍法と 2-opt | 4671 | 84.6 | |
| （大枠を k-means に変える）上に加えて組をまたぐ直しを3回 | 4157 | 75.3 | |

時間は、ほかの処理も動いている PC で2回測った小さいほう。ぶれが大きいので目安。

- 一段の貪欲から二段にするだけで 10 % 短くなる。一段の貪欲は、各車が近い点を取り合って進むので、終盤に遠くの取り残しを拾いに行く長い線ができる。先に受け持ちを分けると、それが無くなる。
- 細部の 2-opt が一番大きい（90.2 → 74.3）。大枠を決めた後なら、1組 100 点の小さな問題なので、すぐ終わる。
- 組をまたぐ直しで、さらに 4 ポイント（74.3 → 70.4）。個数だけ揃えた大枠の偏りを、細部を作った後で直している。
- 大枠を8通り試すと、もう 1 ポイント（70.4 → 69.2）。時間は8倍かかる。組をまたぐ直しを入れずに8通り試すだけ（`tries = 8, rounds = 0`）だと 3965（71.8）で、直しを入れた1通り（70.4）に届かない。この題材では、大枠を何通りも試すより、直しを入れるほうが効いた。
- 大枠の作り方で結果は大きく変わる。同じ「最近傍法と 2-opt」でも、角度で等分なら 74.3、k-means なら 84.6。k-means は個数も広さも揃えないので、組ごとの道のりが揃わない（理由は見立て。組ごとの道のりの内訳までは測っていない）。組をまたぐ直しを入れても 75.3 で、角度で分けた直しなし（74.3）に届かない。大枠が悪いと、細部では取り返せない。

## 落とし穴

- 大枠の評価が粗すぎると、細部を作ったときに偏る。上の例では「個数を同じにする」だけなので、点がまばらな方角の車は道のりが長くなる。組をまたぐ直しか、大枠の評価を少し細かくする（個数ではなく、組の点を囲む広さや、重心までの距離の合計を揃える）ことで埋める。
- 大枠を1通りしか試さないのは危ない。細部まで作るのが速いなら、大枠を変えて何度も作り、本当のスコアで比べる。
- 細部の段階で時間を使い切ると、組をまたぐ直しができない。時間は「大枠を試す回数 × 細部1回の時間」で見積もる。
- 組ごとに独立に最適にしても、全体の最適とは限らない。境目にある点はどちらの組でもよいことが多いので、直しは境目の点から試すと当たりやすい。
- 分けた後に全体を焼きなます手もある。二段で作った解は、[焼きなまし](sa_basic.md) の初期解として使える。

## 使われた過去問

- [AHC011](../problems/ahc011.md)：完成図を作る → その完成図へスライドパズルを解く
- [AHC028](../problems/ahc028.md)：単語の順番を探し、キーの位置は DP
- [AHC034](../problems/ahc034.md)：経路を決め、運ぶ量は最小費用流
- [AHC060](../problems/ahc060.md)：切り替え時刻を探し、歩き方は貪欲
- [AHC004](../problems/ahc004.md)：断片を先につなげてから置く

## 関連

- [貪欲・構築の進め方](../guide/greedy.md)
- [評価値で選ぶ貪欲](greedy_eval.md)：細部を作る貪欲
- [解の一部を決めると残りが最適に解ける形](partial_dp.md)：細部が DP などで最適に解けるなら、大枠だけを探索する
- [2-opt](tsp_2opt.md)、[複数の車で回る](multi_vehicle.md)
- [手法の選び方](../guide/approach.md)
