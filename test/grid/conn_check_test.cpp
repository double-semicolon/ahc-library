#include "grid/conn_check.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
const int R8[8] = {-1, 1, 0, 0, -1, -1, 1, 1}, C8[8] = {0, 0, -1, 1, -1, 1, -1, 1};
int comps(const vector<vector<int>> &g, int nd)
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
            rep(d, nd)
            {
                ll ny = y + R8[d], nx = x + C8[d];
                if (ny < 0 || ny >= h || nx < 0 || nx >= w || !g[ny][nx] || seen[ny][nx]) continue;
                seen[ny][nx] = 1;
                st.push_back({ny, nx});
            }
        }
    }
    return k;
}
bool hole(const vector<vector<int>> &g, int nd)
{
    int h = g.size(), w = g[0].size();
    vector<vector<int>> o(h + 2, vector<int>(w + 2, 1));
    rep(r, h) rep(c, w) o[r + 1][c + 1] = !g[r][c];
    return comps(o, nd) != 1;
}
int main()
{
    rep(m, 256)
    {
        vector<vector<int>> g(3, vector<int>(3, 0));
        int k = 0, n4 = 0;
        rep(r, 3) rep(c, 3) if (r != 1 || c != 1) g[r][c] = m >> k & 1, k++;
        n4 = g[0][1] + g[1][0] + g[1][2] + g[2][1];
        int m2 = nb8(1, 1, [&](int r, int c) { return g[r][c] != 0; });
        CHK(m2 == m);
        vector<int> flat(25, 0);
        rep(r, 3) rep(c, 3) flat[(r + 1) * 5 + c + 1] = g[r][c];
        CHK(nb8(flat.data(), 12, 5, 1) == m);
        {
            auto t = g;
            rep(r, 3) rep(c, 3) if ((r + c) % 2 == 0) t[r][c] = 0;
            int touched = 0;
            auto u = g;
            vector<pll> st;
            rep(r, 3) rep(c, 3) if ((r + c) % 2 == 1 && u[r][c] && st.empty()) st.push_back({r, c}), u[r][c] = 2;
            while (!st.empty())
            {
                auto [y, x] = st.back();
                st.pop_back();
                rep(d, 4)
                {
                    ll ny = y + R4[d], nx = x + C4[d];
                    if (ny < 0 || ny > 2 || nx < 0 || nx > 2 || u[ny][nx] != 1) continue;
                    u[ny][nx] = 2;
                    st.push_back({ny, nx});
                }
            }
            rep(r, 3) rep(c, 3) if ((r + c) % 2 == 1 && u[r][c] == 2) touched++;
            CHK(conn_tab.ok4[m] == (n4 >= 1 && touched == n4));
        }
        CHK(conn_tab.ok8[m] == (m != 0 && comps(g, 8) == 1));
    }
    ll cnt4 = 0, cnt8 = 0;
    rep(m, 256) cnt4 += conn_tab.ok4[m], cnt8 += conn_tab.ok8[m];
    ll tot = 0, ok_tab = 0, ok_true = 0, miss = 0, miss_nohole = 0;
    vector<pll> sizes = {{4, 4}, {3, 5}, {5, 3}, {2, 7}};
    for (auto [h, w] : sizes) rep(nd8, 2)
    {
        int nd = nd8 ? 8 : 4;
        rep(bits, 1LL << (h * w))
        {
            vector<vector<int>> g(h, vector<int>(w));
            rep(r, h) rep(c, w) g[r][c] = bits >> (r * w + c) & 1;
            if (popcnt(bits) < 2 || comps(g, nd) != 1) continue;
            bool hl = hole(g, nd8 ? 4 : 8);
            rep(r, h) rep(c, w) if (g[r][c])
            {
                int m = nb8(r, c, [&](int y, int x) { return y >= 0 && y < h && x >= 0 && x < w && g[y][x]; });
                bool tab = nd8 ? conn_tab.ok8[m] : conn_tab.ok4[m];
                g[r][c] = 0;
                bool tr = comps(g, nd) == 1;
                g[r][c] = 1;
                CHK(!tab || tr);
                if (!hl) CHK(tab == tr);
                if (!nd8)
                {
                    tot++, ok_tab += tab, ok_true += tr;
                    if (tr && !tab) miss++, miss_nohole += !hl;
                }
            }
        }
    }
    CHK(miss_nohole == 0);
    rep(it, 300)
    {
        int h = rng.rnd(5, 12), w = rng.rnd(5, 12);
        vector<vector<int>> g(h, vector<int>(w, 0));
        g[rng.rnd(h)][rng.rnd(w)] = 1;
        rep(q, 200)
        {
            int r = rng.rnd(h), c = rng.rnd(w);
            int m = nb8(r, c, [&](int y, int x) { return y >= 0 && y < h && x >= 0 && x < w && g[y][x]; });
            if (!g[r][c])
            {
                if (m & 0x5A)
                {
                    g[r][c] = 1;
                    CHK(comps(g, 4) == 1);
                }
            }
            else
            {
                g[r][c] = 0;
                bool tr = comps(g, 4) == 1;
                CHK(!conn_tab.ok4[m] || tr);
                if (!conn_tab.ok4[m]) g[r][c] = 1;
            }
        }
    }
    cout << "ok conn_check ok4=" << cnt4 << " ok8=" << cnt8 << " tot=" << tot << " tab=" << ok_tab << " true=" << ok_true << " miss=" << miss << lf;
    return 0;
}
