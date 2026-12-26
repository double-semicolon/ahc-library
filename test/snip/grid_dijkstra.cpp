#include "grid/grid.h"
#include "pattern/grid_dijkstra_0.inc"
#include "pattern/grid_dijkstra_1.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 1200)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8), mode = it % 3;
        Grid g(h, w);
        int n = g.n;
        rep(v, n) rep(d, 4) if (rng.rnd(5) == 0) g.cut(v, d);
        vector<int> cw(n);
        vector<array<int, 4>> ew(n);
        int mx = mode == 2 ? 2 : 10, lo = mode == 2 ? 0 : (int)rng.rnd(2);
        rep(v, n) cw[v] = rng.rnd(lo, mx);
        rep(v, n) rep(d, 4) if (g.to[v][d] >= 0)
        {
            int x = rng.rnd(lo, mx);
            if (rng.rnd(12) == 0) x = -1;
            ew[v][d] = ew[g.to[v][d]][d ^ 1] = x;
        }
        auto cost = [&](int v, int d, int u) { return mode == 0 ? cw[u] : ew[v][d]; };
        vector<vector<ll>> fw(n, vector<ll>(n, 1e9));
        rep(v, n)
        {
            fw[v][v] = 0;
            rep(d, 4) if (g.to[v][d] >= 0 && cost(v, d, g.to[v][d]) >= 0) chmin(fw[v][g.to[v][d]], (ll)cost(v, d, g.to[v][d]));
        }
        rep(k, n) rep(i, n) rep(j, n) chmin(fw[i][j], fw[i][k] + fw[k][j]);
        GDijk dj(g);
        Bfs01 bf(g);
        rep(q, 6)
        {
            int s = rng.rnd(n);
            dj.run(s, cost);
            if (mode == 2) bf.run(s, cost);
            rep(t, n)
            {
                ll e = fw[s][t] > 1e8 ? -1 : fw[s][t];
                CHK(dj.get(t) == e);
                if (mode == 2) CHK(bf.get(t) == e);
                rep(z, mode == 2 ? 2 : 1)
                {
                    string p = z ? bf.path(t) : dj.path(t);
                    if (e < 0 || t == s)
                    {
                        CHK(p.empty());
                        continue;
                    }
                    int v = s;
                    ll tot = 0;
                    for (char ch : p)
                    {
                        int d = dir_of(ch);
                        CHK(g.to[v][d] >= 0 && cost(v, d, g.to[v][d]) >= 0);
                        tot += cost(v, d, g.to[v][d]);
                        v = g.to[v][d];
                    }
                    CHK(v == t && tot == e);
                }
            }
            int t = rng.rnd(n);
            dj.run(s, cost, t);
            CHK(dj.get(t) == (fw[s][t] > 1e8 ? -1 : fw[s][t]));
            string p = dj.path(t);
            CHK(g.walk(s, p) == (fw[s][t] > 1e8 ? -1 : t) || (fw[s][t] > 1e8 && p.empty()));
        }
    }
    cout << "ok snippets grid_dijkstra" << lf;
    return 0;
}
