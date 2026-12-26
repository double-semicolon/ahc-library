#include "base.h"
#include "pattern/route_insert_0.inc"
#include "pattern/route_insert_1.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll calc(const vvll &d, const vll &p)
{
    ll n = p.size(), s = 0;
    rep(i, n) s += d[p[i]][p[(i + 1) % n]];
    return s;
}
int main()
{
    ll hit = 0, tot = 0;
    rep(it, 60)
    {
        ll n = rng.rnd(1, 9);
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(100), y[i] = rng.rnd(100);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
        ll s = rng.rnd(n);
        vll p = ins_build(d, s), c = p;
        sort(c.begin(), c.end());
        if ((ll)p.size() != n || p[0] != s)
            fail("build");
        rep(i, n) if (c[i] != i) fail("build perm");
        ll k = rng.rnd(0, n);
        vll o(n);
        iota(o.begin(), o.end(), 0);
        ll opt = INF;
        do
        {
            if (o[0] != 0)
                break;
            opt = min(opt, calc(d, vll(o.begin(), o.begin() + k + 1)));
        } while (next_permutation(o.begin(), o.end()));
        Pick t(d);
        t.init(k);
        ll a0 = t.cur;
        if (a0 != calc(d, t.p))
            fail("init len");
        t.sa(timer.ms() + 10, 20, 0.5);
        if ((ll)t.p.size() != k + 1 || t.p[0] != 0 || t.cur != calc(d, t.p) || t.cur > a0 || t.cur < opt)
            fail("pick");
        vll cnt(n, 0);
        for (ll v : t.p) cnt[v]++;
        rep(i, n) if (cnt[i] > 1 || (cnt[i] == 1) != (bool)t.in[i]) fail("pick set");
        tot++;
        hit += t.cur == opt;
    }
    cout << "opt " << hit << "/" << tot << endl;
    if (hit * 10 < tot * 8)
        fail("weak");
    cout << "ok" << endl;
}
