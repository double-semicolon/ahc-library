#include "base.h"
#include "pattern/approx_eval_0.inc"

ll full()
{
    vvll d(n, vll(n, INF));
    rep(v, n)
    {
        d[v][v] = 0;
        for (auto [u, w] : g[v]) d[v][u] = min(d[v][u], w);
    }
    rep(k, n) rep(i, n) rep(j, n)
        if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    ll r = 0;
    rep(i, n) rep(j, n) r += d[i][j] == INF ? far : d[i][j];
    return r;
}

int main()
{
    rep(c, 30)
    {
        n = rng.rnd(2, 40);
        g.assign(n, {});
        ll m = rng.rnd(0, n * 3);
        if (c % 3 == 0) rep(v, 1, n)
        {
            ll u = rng.rnd(v), w = rng.rnd(1, 100);
            g[v].pub({u, w}), g[u].pub({v, w});
        }
        rep(e, m)
        {
            ll u = rng.rnd(n), v = rng.rnd(n), w = rng.rnd(1, 100);
            if (u == v) continue;
            g[v].pub({u, w}), g[u].pub({v, w});
        }
        vll a(n);
        iota(all(a), 0);
        ll f = full();
        assert(apx(a) == f);
        assert(apx({}) == 0);
        ll k = rng.rnd(n + 1);
        vll x(a.begin(), a.begin() + k), y(a.begin() + k, a.end());
        ll p = apx(x), q = apx(y);
        assert(p + q == f);
        assert(p >= 0 && p <= f);
        reverse(all(a));
        assert(apx(a) == f);
    }
    cout << "ok" << lf;
}
