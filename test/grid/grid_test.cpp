#include "grid/grid.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    CHK(string(DCH) == "UDLR");
    rep(d, 4) CHK(DR[d] == -DR[d ^ 1] && DC[d] == -DC[d ^ 1] && dir_of(DCH[d]) == d);
    CHK(dir_of('X') == -1);
    {
        set<pll> s;
        rep(d, 8) s.insert({DR[d], DC[d]});
        CHK(s.size() == 8 && !s.count({0, 0}));
        rep(d, 4) CHK(abs(DR[d]) + abs(DC[d]) == 1);
    }
    rep(it, 3000)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8);
        Grid g(h, w);
        CHK(g.n == h * w);
        vs hw(max(0, h - 1), string(w, '0')), vw(h, string(max(0, w - 1), '0')), cell(h, string(w, '.'));
        int mode = rng.rnd(3);
        if (mode == 1)
        {
            for (auto &s : hw) for (char &ch : s) if (rng.rnd(4) == 0) ch = '1';
            for (auto &s : vw) for (char &ch : s) if (rng.rnd(4) == 0) ch = '1';
            g.walls(hw, vw);
        }
        if (mode == 2)
        {
            for (auto &s : cell) for (char &ch : s) if (rng.rnd(4) == 0) ch = '#';
            g.cells(cell);
        }
        auto can = [&](int r, int c, int d) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= h || nc < 0 || nc >= w) return false;
            if (cell[r][c] == '#' || cell[nr][nc] == '#') return false;
            if (d == 0) return hw[nr][c] == '0';
            if (d == 1) return hw[r][c] == '0';
            if (d == 2) return vw[r][nc] == '0';
            return vw[r][c] == '0';
        };
        rep(r, h) rep(c, w)
        {
            int v = g.id(r, c);
            CHK(g.row(v) == r && g.col(v) == c && g.in(r, c));
            rep(d, 4) CHK(g.to[v][d] == (can(r, c, d) ? g.id(r + DR[d], c + DC[d]) : -1));
        }
        CHK(!g.in(-1, 0) && !g.in(0, -1) && !g.in(h, 0) && !g.in(0, w));
        vector<vector<ll>> fw(g.n, vector<ll>(g.n, 1e9));
        rep(v, g.n)
        {
            fw[v][v] = 0;
            rep(d, 4) if (g.to[v][d] >= 0) fw[v][g.to[v][d]] = 1;
        }
        rep(k, g.n) rep(i, g.n) rep(j, g.n) chmin(fw[i][j], fw[i][k] + fw[k][j]);
        auto D = g.all_dist();
        rep(s, g.n)
        {
            CHK(D[s] == g.bfs(s));
            rep(t, g.n)
            {
                CHK(D[s][t] == (fw[s][t] > 1e8 ? -1 : fw[s][t]));
                string p = g.path(s, D[t]);
                if (D[t][s] < 0)
                {
                    CHK(p.empty() && g.step(s, D[t]) == -1);
                }
                else
                {
                    CHK((int)p.size() == D[t][s] && g.walk(s, p) == t);
                }
                if (mode == 0) CHK(D[s][t] == g.manh(s, t));
            }
        }
        if (g.to[0][1] < 0 && h > 1) CHK(g.walk(0, "D") == -1);
    }
    cout << "ok grid" << lf;
    return 0;
}
