#include "base.h"
#include "pattern/dfs_prune_0.inc"
#include "pattern/dfs_prune_1.inc"

double pathLen(const vector<vector<double>>& d, const vll& p)
{
    ll m = p.size();
    double s = d[0][p[0]] + d[p[m - 1]][m + 1];
    rep(i, m - 1) s += d[p[i]][p[i + 1]];
    return s;
}

bool isPerm(const vll& p, ll m)
{
    if ((ll)p.size() != m)
        return false;
    vll c(m + 2);
    for (ll v : p)
    {
        if (v < 1 || v > m || c[v])
            return false;
        c[v] = 1;
    }
    return true;
}

int main()
{
    rng.seed(7);
    rep(it, 600)
    {
        ll m = 1 + it % 8;
        vector<double> x(m + 2), y(m + 2);
        bool grid = it % 5 == 0;
        rep(i, m + 2)
        {
            x[i] = grid ? (double)rng.rnd(4) : rng.rnd01() * 1000;
            y[i] = grid ? (double)rng.rnd(4) : rng.rnd01() * 1000;
        }
        vector<vector<double>> d(m + 2, vector<double>(m + 2));
        rep(i, m + 2) rep(j, m + 2) d[i][j] = hypot(x[i] - x[j], y[i] - y[j]);
        if (it % 7 == 0)
            rep(i, m + 2) d[i][m + 1] = d[m + 1][i] = 0;
        vll init(m);
        iota(all(init), 1);
        rep(i, m) swap(init[i], init[rng.rnd(i, m)]);
        vll p(m);
        iota(all(p), 1);
        double e = 1e18;
        do
            chmin(e, pathLen(d, p));
        while (nexper(p));
        OrdDfs s;
        double r = s.solve(d, init, (ll)4e18, 1e18);
        if (s.cut || !isPerm(s.best, m) || abs(r - e) > 1e-7 || abs(pathLen(d, s.best) - r) > 1e-7)
        {
            cout << "NG exact " << it << " " << r << " " << e << endl;
            return 1;
        }
        ll lim = 1 + rng.rnd(60);
        double r2 = s.solve(d, init, lim, 1e18);
        if (!isPerm(s.best, m) || abs(pathLen(d, s.best) - r2) > 1e-7 || r2 > pathLen(d, init) + 1e-9 || r2 < e - 1e-7 || s.nodes > lim + 1)
        {
            cout << "NG cut " << it << endl;
            return 1;
        }
        double r3 = s.solve(d, init, (ll)4e18, -1);
        if (!isPerm(s.best, m) || abs(pathLen(d, s.best) - r3) > 1e-7 || r3 > pathLen(d, init) + 1e-9 || s.nodes > 256)
        {
            cout << "NG time " << it << endl;
            return 1;
        }
    }
    rep(it, 6)
    {
        ll n = 12 + it * 9, w = 3 + it;
        vector<double> x(n), y(n);
        rep(i, n) x[i] = rng.rnd01() * 1000, y[i] = rng.rnd01() * 1000;
        vll tour(n);
        iota(all(tour), 0);
        rep(i, n) swap(tour[i], tour[rng.rnd(i, n)]);
        auto len = [&]() {
            double s = 0;
            rep(i, n) s += hypot(x[tour[i]] - x[tour[(i + 1) % n]], y[tour[i]] - y[tour[(i + 1) % n]]);
            return s;
        };
        double b = len();
        double g = windowOpt(tour, x, y, w, 1e18);
        double a = len();
        vll c(n);
        for (ll v : tour)
            c[v]++;
        bool okp = true;
        rep(i, n) if (c[i] != 1) okp = false;
        if (!okp || g < 0 || a > b + 1e-7 || abs(b - g - a) > 1e-6)
        {
            cout << "NG window " << it << " " << b << " " << a << " " << g << endl;
            return 1;
        }
        double g2 = windowOpt(tour, x, y, w, 1e18);
        if (g2 > 1e-7)
        {
            cout << "NG window2 " << it << " " << g2 << endl;
            return 1;
        }
    }
    cout << "ok dfs_prune" << lf;
}
