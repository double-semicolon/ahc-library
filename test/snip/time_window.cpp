#include "base.h"
#include "pattern/time_window_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
pll full(const vll &q)
{
    ll t = 0, ds = 0, l = 0;
    rep(k, 1, n)
    {
        ll v = q[k];
        ds += d[q[k - 1]][v];
        t += d[q[k - 1]][v];
        l += max(0LL, t - la[v]);
        t = max(t, ea[v]);
    }
    return {ds, l};
}
void gen(ll m, ll wd)
{
    n = m;
    vll x(n), y(n);
    rep(i, n) x[i] = rng.rnd(100), y[i] = rng.rnd(100);
    d.assign(n, vll(n));
    rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
    ea.assign(n, 0), la.assign(n, 0);
    rep(i, 1, n)
    {
        ll c = rng.rnd(40 * n);
        ea[i] = rng.rnd(3) == 0 ? 0 : max(0LL, c - rng.rnd(wd + 1));
        la[i] = c + rng.rnd(wd + 1);
    }
}
int main()
{
    rep(tc, 200)
    {
        gen(rng.rnd(2, 30), rng.rnd(3) == 0 ? 5 : 200);
        tw_init();
        pll f = full(p);
        if (f.first != dist || f.second != late)
            fail("init");
        rep(it, 300)
        {
            ll i = rng.rnd(1, n), j = rng.rnd(1, n);
            if (i == j)
                continue;
            vll old = p;
            if (rng.rnd(2))
                swap(p[i], p[j]);
            else if (i < j)
                rotate(p.begin() + i, p.begin() + i + 1, p.begin() + j + 1);
            else
                rotate(p.begin() + j, p.begin() + i, p.begin() + i + 1);
            ll l = min(i, j), r = max(i, j), dd, dt;
            ll e = tw_walk(l, r, dd, dt);
            pll g = full(p);
            if (g.first != dist + dd || g.second != late + dt)
                fail("walk");
            if (rng.rnd(2))
            {
                rep(q, l, e) dep[q] = nd[q], lt[q] = nl[q], lg[q] = ng[q];
                dist += dd, late += dt;
                vll a = dep, b = lt, c = lg;
                tw_all();
                if (a != dep || b != lt || c != lg)
                    fail("copy");
            }
            else
                p = old;
        }
    }
    rep(tc, 30)
    {
        gen(rng.rnd(2, 8), 60);
        tw_init();
        pll f0 = {late, dist};
        vll q(n);
        iota(q.begin(), q.end(), 0);
        pll opt = {INF, INF};
        do
        {
            pll f = full(q);
            opt = min(opt, pll{f.second, f.first});
        } while (next_permutation(q.begin() + 1, q.end()));
        tw_sa(timer.ms() + 20, 20, 0.5, 1, 50, 5);
        vll c = p;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) fail("perm");
        if (p[0] != 0)
            fail("start");
        pll f = full(p);
        if (f.first != dist || f.second != late || late != bl || dist != bd)
            fail("sa sum");
        pll g = {late, dist};
        if (g > f0 || g < opt)
            fail("range");
    }
    cout << "ok" << endl;
    return 0;
}
