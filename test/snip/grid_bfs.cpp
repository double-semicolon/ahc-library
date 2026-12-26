#include "base.h"
#include "pattern/grid_bfs_0.inc"
#include "pattern/grid_bfs_1.inc"
#include "pattern/grid_bfs_2.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 1500)
    {
        int h = rng.rnd(1, 9), w = rng.rnd(1, 9);
        vs g(h, string(w, '.'));
        rep(r, h) rep(c, w) if (rng.rnd(4) == 0) g[r][c] = '#';
        Bfs b(g);
        int n = h * w;
        vector<vector<ll>> fw(n, vector<ll>(n, 1e9));
        rep(r, h) rep(c, w) if (g[r][c] != '#')
        {
            fw[r * w + c][r * w + c] = 0;
            if (r + 1 < h && g[r + 1][c] != '#') fw[r * w + c][r * w + c + w] = fw[r * w + c + w][r * w + c] = 1;
            if (c + 1 < w && g[r][c + 1] != '#') fw[r * w + c][r * w + c + 1] = fw[r * w + c + 1][r * w + c] = 1;
        }
        rep(k, n) rep(i, n) rep(j, n) chmin(fw[i][j], fw[i][k] + fw[k][j]);
        auto D = all_pairs(b);
        rep(i, n) rep(j, n) CHK(D[i][j] == (fw[i][j] > 1e8 ? -1 : fw[i][j]));
        rep(q, 20)
        {
            int s = rng.rnd(n), lim = rng.rnd(0, 6);
            if (g[s / w][s % w] == '#') continue;
            int sid = b.id(s / w, s % w);
            CHK(b.row(sid) == s / w && b.col(sid) == s % w);
            int cnt = b.run(sid, lim), br = 0;
            rep(j, n)
            {
                int e = (D[s][j] >= 0 && D[s][j] <= lim) ? D[s][j] : -1;
                br += e >= 0;
                CHK(b.get(b.id(j / w, j % w)) == e);
            }
            CHK(cnt == br);
            rep(i, cnt - 1) CHK(b.dist[b.que[i]] <= b.dist[b.que[i + 1]]);
            int t = rng.rnd(n);
            if (g[t / w][t % w] == '#') continue;
            string p = bfs_path(b, sid, b.id(t / w, t % w));
            if (D[s][t] < 0)
            {
                CHK(p.empty());
                continue;
            }
            CHK((int)p.size() == D[s][t]);
            int r = s / w, c = s % w;
            for (char ch : p)
            {
                r += ch == 'D' ? 1 : ch == 'U' ? -1 : 0;
                c += ch == 'R' ? 1 : ch == 'L' ? -1 : 0;
                CHK(r >= 0 && r < h && c >= 0 && c < w && g[r][c] != '#');
            }
            CHK(r * w + c == t);
        }
    }
    cout << "ok snippets grid_bfs" << lf;
    return 0;
}
