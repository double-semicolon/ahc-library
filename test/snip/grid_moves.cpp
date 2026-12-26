#include "grid/grid.h"
#include "pattern/grid_moves_0.inc"
#include "pattern/grid_moves_1.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
Grid make(int h, int w, int p)
{
    Grid g(h, w);
    vs hw(max(0, h - 1), string(w, '0')), vw(h, string(max(0, w - 1), '0'));
    for (auto &s : hw) for (char &ch : s) if (rng.rnd(100) < p) ch = '1';
    for (auto &s : vw) for (char &ch : s) if (rng.rnd(100) < p) ch = '1';
    g.walls(hw, vw);
    return g;
}
int main()
{
    rep(it, 400)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8);
        Grid g = make(h, w, 15);
        int s = rng.rnd(g.n);
        auto D = g.all_dist();
        vector<int> pts;
        rep(v, g.n) if (v != s && D[s][v] >= 0 && rng.rnd(4) == 0 && pts.size() < 7) pts.push_back(v);
        string res = visit_all(g, s, pts);
        int v = s;
        set<int> seen;
        for (char ch : res)
        {
            v = g.to[v][dir_of(ch)];
            CHK(v >= 0);
            seen.insert(v);
        }
        for (int p : pts) CHK(seen.count(p));
        vector<int> o = pts;
        sort(all(o));
        ll opt = INF;
        do
        {
            ll len = 0;
            int c = s;
            for (int p : o) len += D[c][p], c = p;
            chmin(opt, len);
        } while (nexper(o));
        if (pts.empty()) opt = 0;
        ll nn = 0;
        {
            int c = s;
            vector<int> rest = pts;
            while (!rest.empty())
            {
                int b = 0;
                rep(j, rest.size()) if (D[c][rest[j]] < D[c][rest[b]]) b = j;
                nn += D[c][rest[b]];
                c = rest[b];
                rest.erase(rest.begin() + b);
            }
        }
        CHK(opt <= (ll)res.size() && (ll)res.size() <= nn);
    }
    ll okc = 0, tot = 0;
    rep(it, 300)
    {
        int h = rng.rnd(1, 7), w = rng.rnd(1, 7);
        Grid g = make(h, w, 10);
        int k = rng.rnd(1, min(5, g.n) + 1), tmax = 40;
        vector<int> cells(g.n);
        iota(all(cells), 0);
        rep(i, g.n) swap(cells[i], cells[rng.rnd(i, g.n)]);
        vector<int> st(cells.begin(), cells.begin() + k);
        rep(i, g.n) swap(cells[i], cells[rng.rnd(i, g.n)]);
        vector<int> gl(cells.begin(), cells.begin() + k);
        Reserve rs(g, tmax);
        vector<vector<int>> pos;
        auto D = g.all_dist();
        rep(i, k)
        {
            string res;
            bool ok = rs.plan(st[i], gl[i], res);
            tot++;
            if (i == 0) CHK(ok == (D[st[i]][gl[i]] >= 0) && (!ok || (int)res.size() == D[st[i]][gl[i]]));
            if (!ok)
            {
                CHK(res.empty());
                continue;
            }
            okc++;
            CHK((int)res.size() <= tmax);
            vector<int> ps = {st[i]};
            rep(t, tmax)
            {
                int v = ps.back();
                if (t < (ll)res.size() && res[t] != '.')
                {
                    v = g.to[v][dir_of(res[t])];
                    CHK(v >= 0);
                }
                ps.push_back(v);
            }
            CHK(ps.back() == gl[i]);
            CHK(res.empty() || res.back() != '.');
            for (auto &q : pos) rep(t, tmax + 1)
            {
                CHK(q[t] != ps[t]);
                if (t < tmax) CHK(!(q[t] == ps[t + 1] && q[t + 1] == ps[t]));
            }
            rep(t, tmax + 1) CHK(rs.occ[t][ps[t]] == rs.cnt - 1);
            pos.push_back(ps);
        }
    }
    CHK(okc * 2 >= tot);
    cout << "ok snippets grid_moves " << okc << "/" << tot << lf;
    return 0;
}
