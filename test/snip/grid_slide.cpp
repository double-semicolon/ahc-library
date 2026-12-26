#include "grid/grid.h"
#include "pattern/grid_slide_0.inc"
#include "pattern/grid_slide_1.inc"
#include "pattern/grid_slide_2.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 1500)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8);
        Grid g(h, w);
        int n = g.n;
        if (it % 2)
        {
            rep(v, n) rep(d, 4) if (rng.rnd(6) == 0) g.cut(v, d);
        }
        else
        {
            rep(v, n) if (rng.rnd(6) == 0) g.block(v);
        }
        auto st = slide_to(g);
        rep(v, n) rep(d, 4)
        {
            int u = v;
            rep(k, 10) if (g.to[u][d] >= 0) u = g.to[u][d];
            CHK(st[v][d] == u && g.to[u][d] < 0);
        }
        rep(mv, 2)
        {
            vector<vector<ll>> fw(n, vector<ll>(n, 1e9));
            rep(v, n)
            {
                fw[v][v] = 0;
                rep(d, 4)
                {
                    if (st[v][d] != v) fw[v][st[v][d]] = 1;
                    if (mv && g.to[v][d] >= 0) fw[v][g.to[v][d]] = 1;
                }
            }
            rep(k, n) rep(i, n) rep(j, n) chmin(fw[i][j], fw[i][k] + fw[k][j]);
            rep(q, 12)
            {
                int s = rng.rnd(n), t = rng.rnd(n);
                auto p = slide_path(g, st, s, t, mv);
                if (fw[s][t] > 1e8 || s == t)
                {
                    CHK(p.empty());
                    continue;
                }
                CHK((ll)p.size() == fw[s][t]);
                int v = s;
                for (auto a : p)
                {
                    CHK(a.kind == 'S' || (mv && a.kind == 'M'));
                    int u = a.kind == 'S' ? st[v][a.d] : g.to[v][a.d];
                    CHK(u >= 0 && u != v);
                    v = u;
                }
                CHK(v == t);
            }
        }
        int m = n * 4;
        vector<vector<ll>> fw(m, vector<ll>(m, 1e9));
        rep(v, n) rep(d, 4)
        {
            int x = v * 4 + d;
            fw[x][x] = 0;
            if (g.to[v][d] >= 0) fw[x][g.to[v][d] * 4 + d] = 1;
            int l = d == 0 ? 2 : d == 2 ? 1 : d == 1 ? 3 : 0;
            fw[x][v * 4 + l] = 1;
            fw[v * 4 + l][x] = 1;
        }
        if (m <= 100)
        {
            rep(k, m) rep(i, m) rep(j, m) chmin(fw[i][j], fw[i][k] + fw[k][j]);
            rep(q, 4)
            {
                int s = rng.rnd(n), sd = rng.rnd(4);
                auto ds = dir_bfs(g, s, sd);
                rep(y, m) CHK(ds[y] == (fw[s * 4 + sd][y] > 1e8 ? -1 : fw[s * 4 + sd][y]));
            }
        }
    }
    rep(d, 4) CHK(TR[TL[d]] == d && TL[TL[d]] == (d ^ 1));
    cout << "ok snippets grid_slide" << lf;
    return 0;
}
