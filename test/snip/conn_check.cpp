#include "grid/conn_check.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int comps(const vector<vector<int>> &g)
{
    int h = g.size(), w = g[0].size(), k = 0;
    vector<vector<int>> seen(h, vector<int>(w, 0));
    rep(r, h) rep(c, w) if (g[r][c] && !seen[r][c])
    {
        k++;
        vector<pll> st = {{r, c}};
        seen[r][c] = 1;
        while (!st.empty())
        {
            auto [y, x] = st.back();
            st.pop_back();
            const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
            rep(d, 4)
            {
                ll ny = y + R4[d], nx = x + C4[d];
                if (ny < 0 || ny >= h || nx < 0 || nx >= w || !g[ny][nx] || seen[ny][nx]) continue;
                seen[ny][nx] = 1;
                st.push_back({ny, nx});
            }
        }
    }
    return k;
}
int main()
{
    ll adds = 0, dels = 0;
    rep(it, 300)
    {
        int h = rng.rnd(1, 9), w = rng.rnd(1, 9);
        vector<vector<int>> in(h, vector<int>(w, 0));
        in[rng.rnd(h)][rng.rnd(w)] = 1;
        rep(q, 150)
        {
            int r = rng.rnd(h), c = rng.rnd(w);
#include "src/grid/conn_check_0.inc"
            CHK(!(can_add && can_del));
            if (can_add) in[r][c] = 1, adds++;
            if (can_del && rng.rnd(2)) in[r][c] = 0, dels++;
            CHK(comps(in) == 1);
        }
    }
    CHK(adds > 1000 && dels > 1000);
    cout << "ok snippets conn_check" << lf;
    return 0;
}
