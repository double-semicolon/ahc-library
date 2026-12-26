#include "base.h"
#include <atcoder/mincostflow>
pair<ll, vll> s0(const vvll& c)
{
#include "pattern/matching_0.inc"
    return {res, to};
}
pair<ll, vll> s3(const vvll& c)
{
#include "pattern/matching_3.inc"
    return {res, to};
}
struct R1
{
    ll gr;
    vll gt, wh;
};
R1 s1(ll n, ll m, const vvll& c)
{
#include "pattern/matching_1.inc"
    return {gr, gt, wh};
}
pair<ll, vll> s2(ll n, ll m, const vvll& c, vll to, vll wh, ll K, double TL)
{
    timer.reset();
    auto asg = [&](const vvll& c2) { return s0(c2); };
#include "pattern/matching_2.inc"
    return {cur, to};
}
bool chk(ll n, ll m, const vvll& c, const vll& to, ll v)
{
    vll us(m, 0);
    ll s = 0;
    rep(i, n)
    {
        if (to[i] < 0 || to[i] >= m || us[to[i]]) return false;
        us[to[i]] = 1;
        s += c[i][to[i]];
    }
    return s == v;
}
int main()
{
    rng.seed(1225);
    rep(tc, 300)
    {
        ll n = rng.rnd(1, 7), m = rng.rnd(n, 8);
        ll mx = tc % 3 == 0 ? 3 : 1000;
        vvll c(n, vll(m));
        rep(i, n) rep(j, m) c[i][j] = rng.rnd(mx);
        vll p(m);
        iota(p.begin(), p.end(), 0);
        ll opt = INF;
        do
        {
            ll s = 0;
            rep(i, n) s += c[i][p[i]];
            chmin(opt, s);
        } while (next_permutation(p.begin(), p.end()));
        auto [res, to] = s0(c);
        if (res != opt || !chk(n, m, c, to, res)) return cout << "NG exact " << res << " " << opt << endl, 1;
        auto [r3, t3h] = s3(c);
        if (r3 != opt || !chk(n, m, c, t3h, r3)) return cout << "NG hun " << r3 << " " << opt << endl, 1;
        auto g = s1(n, m, c);
        if (g.gr < opt || !chk(n, m, c, g.gt, g.gr)) return cout << "NG greedy" << endl, 1;
        rep(j, m) if (g.wh[j] >= 0 && g.gt[g.wh[j]] != j) return cout << "NG wh" << endl, 1;
        auto [cur, t2] = s2(n, m, c, g.gt, g.wh, 3, 1000);
        if (cur < opt || cur > g.gr || !chk(n, m, c, t2, cur)) return cout << "NG part" << endl, 1;
        auto [cur3, t3] = s2(n, m, c, g.gt, g.wh, 8, 1000);
        if (cur3 != opt || !chk(n, m, c, t3, cur3)) return cout << "NG part full " << cur3 << " " << opt << endl, 1;
    }
    rep(tc, 3)
    {
        ll n = 60, m = tc == 0 ? 60 : 80;
        vll ax(n), ay(n), bx(m), by(m);
        rep(i, n) ax[i] = rng.rnd(1000), ay[i] = rng.rnd(1000);
        rep(j, m) bx[j] = rng.rnd(1000), by[j] = rng.rnd(1000);
        vvll c(n, vll(m));
        rep(i, n) rep(j, m) c[i][j] = abs(ax[i] - bx[j]) + abs(ay[i] - by[j]);
        auto [res, to] = s0(c);
        if (!chk(n, m, c, to, res)) return cout << "NG big exact" << endl, 1;
        vvll cn = c;
        rep(i, n) rep(j, m) cn[i][j] -= 700;
        auto [r3, t3h] = s3(cn);
        if (r3 != res - 700 * n || !chk(n, m, cn, t3h, r3)) return cout << "NG big hun " << r3 << " " << res << endl, 1;
        auto g = s1(n, m, c);
        if (g.gr < res || !chk(n, m, c, g.gt, g.gr)) return cout << "NG big greedy" << endl, 1;
        auto [cur, t2] = s2(n, m, c, g.gt, g.wh, 8, 3000);
        if (cur < res || cur > g.gr || !chk(n, m, c, t2, cur)) return cout << "NG big part" << endl, 1;
        cerr << "n " << n << " m " << m << " opt " << res << " greedy " << g.gr << " part " << cur << endl;
    }
    cout << "ok" << endl;
    return 0;
}
