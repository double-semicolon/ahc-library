#include "base.h"
#include "pattern/diff_calc_0.inc"
#include "pattern/diff_calc_1.inc"
#include "pattern/diff_calc_2.inc"
#include "pattern/diff_calc_3.inc"

int main()
{
    rep(tc, 200)
    {
        ll n = rng.rnd(1, 9);
        AdjSum t;
        t.n = n;
        t.p.resize(n);
        iota(t.p.begin(), t.p.end(), 0);
        t.x.resize(n);
        rep(i, n) t.x[i] = rng.rnd(0, 100);
        t.sc = t.full();
        rep(k, 200)
        {
            ll i = rng.rnd(n), j = rng.rnd(n);
            ll b = t.sc;
            ll d = t.swp(i, j);
            assert(t.sc == t.full());
            assert(t.sc - b == d);
            if (k % 3 == 0)
            {
                t.swp(i, j);
                assert(t.sc == b && t.sc == t.full());
            }
        }
    }
    rep(tc, 200)
    {
        ll n = rng.rnd(1, 12), m = rng.rnd(1, 6);
        vll w(n), a(n);
        rep(i, n) w[i] = rng.rnd(1, 20), a[i] = rng.rnd(m);
        Boxes bx;
        bx.init(w, a, m);
        TopScan ts;
        ts.init(bx.s);
        rep(k, 200)
        {
            ll i = rng.rnd(n), q = rng.rnd(m);
            ll p = bx.a[i];
            bx.move(i, q);
            ts.add(p, -w[i]);
            ts.add(q, w[i]);
            vll s(m, 0);
            rep(v, n) s[bx.a[v]] += w[v];
            ll sq = 0, used = 0, mxv = 0;
            rep(b, m) sq += s[b] * s[b], used += s[b] > 0, chmax(mxv, s[b]);
            assert(s == bx.s && sq == bx.sq && used == bx.used && mxv == bx.mx());
            assert(ts.s == s && ts.mx == mxv);
        }
    }
    rep(tc, 200)
    {
        ll m = rng.rnd(1, 8), lim = rng.rnd(1, 6);
        vll s(m);
        rep(b, m) s[b] = rng.rnd(0, lim + 1);
        TopCnt tc2;
        tc2.init(s, lim);
        TopScan ts;
        ts.init(s);
        rep(k, 300)
        {
            ll b = rng.rnd(m);
            ll x = rng.rnd(0, lim + 1) - s[b];
            if (k % 2)
                x = max(-s[b], min(lim - s[b], rng.rnd(2) ? 1LL : -1LL));
            s[b] += x;
            tc2.add(b, x);
            ts.add(b, x);
            ll mxv = *maxel(s);
            assert(tc2.mx == mxv && ts.mx == mxv && tc2.s == s);
        }
    }
    cout << "ok" << lf;
    return 0;
}
