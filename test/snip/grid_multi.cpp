#include "grid/grid.h"
#include "pattern/grid_multi_0.inc"
#include "pattern/grid_multi_1.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
bool valid(const Grid &g, const vector<int> &S, const vector<int> &T, const vector<string> &turns)
{
    int k = S.size();
    vector<int> pos(S);
    for (auto &row : turns)
    {
        vector<int> np(pos);
        rep(i, k) if (row[i] != '.')
        {
            int d = dir_of(row[i]);
            if (d < 0 || g.to[pos[i]][d] < 0) return false;
            np[i] = g.to[pos[i]][d];
        }
        rep(i, k) rep(j, i)
        {
            if (np[i] == np[j]) return false;
            if (np[i] == pos[j] && np[j] == pos[i]) return false;
        }
        pos = np;
    }
    return pos == T;
}
vector<string> rows(const MultiPlan &pl, int k)
{
    vector<string> res(pl.len(), string(k, '.'));
    rep(i, pl.len()) rep(id, k) res[i][id] = pl.at(id, i);
    return res;
}
int main()
{
    {
        Grid g(2, 5);
        for (int c : {0, 2, 3, 4}) g.block(g.id(1, c));
        vector<int> S = {0, 4}, T = {4, 0};
        MultiPlan a(g, 20), b(g, 20);
        CHK(!a.solve(S, T, 1));
        CHK(b.solve(S, T, 2));
        CHK(b.len() == 7 && b.ord[0] == 1);
        CHK(valid(g, S, T, rows(b, 2)));
        int fin = 0, tsum = 0;
        rep(z, 50)
        {
            StepAll st(g, S, T);
            vector<string> turns;
            while (turns.size() < 200 && !st.done()) turns.push_back(st.step());
            if (st.done())
            {
                fin++, tsum += turns.size();
                CHK(valid(g, S, T, turns));
            }
        }
        cout << "pocket stepall " << fin << "/50 avg " << (fin ? (double)tsum / fin : 0) << lf;
        CHK(fin >= 40);
    }
    int ok1 = 0, ok2 = 0, tot = 0;
    rep(it, 400)
    {
        int h = rng.rnd(2, 8), w = rng.rnd(2, 8);
        Grid g(h, w);
        int n = g.n;
        rep(v, n) rep(d, 4) if (rng.rnd(8) == 0) g.cut(v, d);
        auto ds = g.bfs(0);
        vector<int> cs;
        rep(v, n) if (ds[v] >= 0) cs.push_back(v);
        int k = rng.rnd(1, min<ll>(6, cs.size()) + 1);
        vector<int> S, T;
        rep(z, 2)
        {
            rep(i, cs.size()) swap(cs[i], cs[rng.rnd(i, cs.size())]);
            (z ? T : S).assign(cs.begin(), cs.begin() + k);
        }
        tot++;
        MultiPlan pl(g, 40);
        if (pl.solve(S, T, 10))
        {
            ok1++;
            CHK(valid(g, S, T, rows(pl, k)));
            CHK(pl.len() <= 40);
        }
        StepAll st(g, S, T);
        vector<string> turns;
        rep(turn, 300)
        {
            if (st.done()) break;
            turns.push_back(st.step());
            vector<int> keep = st.pos;
            CHK(valid(g, S, keep, turns));
        }
        if (st.done())
        {
            ok2++;
            CHK(valid(g, S, T, turns));
        }
    }
    CHK(ok1 * 2 > tot && ok2 * 4 > tot);
    cout << "ok snippets grid_multi " << ok1 << " " << ok2 << " / " << tot << lf;
    return 0;
}
