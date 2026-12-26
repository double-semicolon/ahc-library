#include "base.h"
#include "grid/conn_check.h"
#include "pattern/grid_region_0.inc"
#include "pattern/grid_region_1.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    ll better = 0, tot = 0;
    rep(it, 80)
    {
        int h = rng.rnd(2, 14), w = rng.rnd(2, 14), k = rng.rnd(1, min(8, h * w) + 1);
        vvll a(h, vll(w));
        rep(r, h) rep(c, w) a[r][c] = rng.rnd(1, 100);
        RegionSA s(a, k);
        ll first = s.score;
        s.run(30000, 2000, 10);
        rep(phase, 2)
        {
            auto colr = [&](int r, int c) { return phase == 0 ? s.col[(r + 1) * s.w2 + c + 1] : s.color(r, c); };
            vll sm(k, 0), area(k, 0);
            vector<vector<int>> adj(k, vector<int>(k, 0));
            rep(r, h) rep(c, w)
            {
                int x = colr(r, c);
                CHK(0 <= x && x < k);
                sm[x] += a[r][c], area[x]++;
                if (r + 1 < h && colr(r + 1, c) != x) adj[x][colr(r + 1, c)]++, adj[colr(r + 1, c)][x]++;
                if (c + 1 < w && colr(r, c + 1) != x) adj[x][colr(r, c + 1)]++, adj[colr(r, c + 1)][x]++;
            }
            ll sc = 0;
            rep(i, k)
            {
                sc += sm[i] * sm[i];
                CHK(area[i] >= 1);
            }
            if (phase == 0)
            {
                CHK(sc == s.score && adj == s.adj);
                rep(i, k) CHK(sm[i] == s.sm[i] && area[i] == s.area[i]);
            }
            else
                CHK(sc == s.best && s.best <= first);
            vector<vector<int>> vis(h, vector<int>(w, 0));
            int comp = 0;
            rep(r, h) rep(c, w) if (!vis[r][c])
            {
                comp++;
                vector<pll> st = {{r, c}};
                vis[r][c] = 1;
                while (!st.empty())
                {
                    auto [y, x] = st.back();
                    st.pop_back();
                    const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
                    rep(d, 4)
                    {
                        ll ny = y + R4[d], nx = x + C4[d];
                        if (ny < 0 || ny >= h || nx < 0 || nx >= w || vis[ny][nx] || colr(ny, nx) != colr(r, c)) continue;
                        vis[ny][nx] = 1;
                        st.push_back({ny, nx});
                    }
                }
            }
            CHK(comp == k);
        }
        {
            AdjKeep t;
            t.init(s.adj);
            vector<int> g = s.col;
            rep(e, 300)
            {
                int p = (rng.rnd(h) + 1) * s.w2 + rng.rnd(w) + 1;
                int x = g[p], y = g[p + s.dd[rng.rnd(4)]];
                if (y < 0 || x == y) continue;
                rep(d, 4)
                {
                    int q = g[p + s.dd[d]];
                    if (q < 0) continue;
                    if (q != x) t.ch(x, q, -1);
                    if (q != y) t.ch(y, q, 1);
                }
                g[p] = y;
                vector<vector<int>> a2(k, vector<int>(k, 0));
                rep(r, h) rep(c, w)
                {
                    int u = (r + 1) * s.w2 + c + 1;
                    for (int d : {1, 3})
                    {
                        int q = g[u + s.dd[d]];
                        if (q >= 0 && q != g[u]) a2[g[u]][q]++, a2[q][g[u]]++;
                    }
                }
                int b2 = 0;
                rep(i, k) rep(j, i) b2 += (a2[i][j] > 0) != (s.adj[i][j] > 0);
                CHK(t.adj == a2 && t.bad == b2);
            }
        }
        tot++, better += s.best < first;
    }
    CHK(better * 10 >= tot * 7);
    cout << "ok snippets grid_region " << better << "/" << tot << lf;
    return 0;
}
