#include "base.h"
#include "grid/conn_check.h"
#include "pattern/grid_connect_0.inc"
#include "pattern/grid_connect_1.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 60)
    {
        int h = rng.rnd(1, 12), w = rng.rnd(1, 12);
        vvll a(h, vll(w));
        rep(r, h) rep(c, w) a[r][c] = rng.rnd(-20, 21);
        int sr = rng.rnd(h), sc = rng.rnd(w);
        auto res = conn_sa(a, sr, sc, 20000, 5, 0.1);
        CHK(res[sr][sc] == 1);
        int cnt = 0;
        ll sc0 = 0;
        rep(r, h) rep(c, w) cnt += res[r][c], sc0 += res[r][c] * a[r][c];
        vector<vector<int>> vis(h, vector<int>(w, 0));
        vector<pll> st = {{sr, sc}};
        vis[sr][sc] = 1;
        int got = 0;
        while (!st.empty())
        {
            auto [y, x] = st.back();
            st.pop_back();
            got++;
            const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
            rep(d, 4)
            {
                ll ny = y + R4[d], nx = x + C4[d];
                if (ny < 0 || ny >= h || nx < 0 || nx >= w || !res[ny][nx] || vis[ny][nx]) continue;
                vis[ny][nx] = 1;
                st.push_back({ny, nx});
            }
        }
        CHK(got == cnt);
        CHK(sc0 >= a[sr][sc]);
        if (h * w <= 16)
        {
            ll opt = -INF;
            rep(bits, 1LL << (h * w)) if (bits >> (sr * w + sc) & 1)
            {
                ll reach = 1LL << (sr * w + sc), s = 0;
                bool ch = true;
                while (ch)
                {
                    ch = false;
                    rep(v, h * w) if ((bits >> v & 1) && !(reach >> v & 1))
                    {
                        bool nb = (v >= w && (reach >> (v - w) & 1)) || (v + w < h * w && (reach >> (v + w) & 1)) || (v % w > 0 && (reach >> (v - 1) & 1)) || (v % w < w - 1 && (reach >> (v + 1) & 1));
                        if (nb) reach |= 1LL << v, ch = true;
                    }
                }
                if (reach != bits) continue;
                rep(v, h * w) if (bits >> v & 1) s += a[v / w][v % w];
                chmax(opt, s);
            }
            CHK(sc0 <= opt);
            CHK(min(h, w) == 1 || sc0 * 10 >= opt * 8 || opt - sc0 <= 10);
        }
    }
    ll yes = 0, no = 0, tabno = 0;
    rep(it, 400)
    {
        int h = rng.rnd(1, 9), w = rng.rnd(1, 9), w2 = w + 2, now = 0;
        vector<char> in((h + 2) * w2, 0);
        vector<int> seen((h + 2) * w2, 0), que((h + 2) * w2);
        in[(rng.rnd(h) + 1) * w2 + rng.rnd(w) + 1] = 1;
        int cnt = 1;
        rep(q, 200)
        {
            int p = (rng.rnd(h) + 1) * w2 + rng.rnd(w) + 1;
            int m = nb8(in.data(), p, w2, (char)1);
            if (!in[p])
            {
                if (m & 0x5A) in[p] = 1, cnt++;
                continue;
            }
            vector<char> keep = in;
            bool got = cut_ok(in, p, w2, seen, que, now);
            CHK(keep == in);
            in[p] = 0;
            int s = -1, reach = 0;
            rep(v, (h + 2) * w2) if (in[v]) s = v;
            if (s >= 0)
            {
                vector<int> st = {s}, vis((h + 2) * w2, 0);
                vis[s] = 1;
                while (!st.empty())
                {
                    int v = st.back();
                    st.pop_back();
                    reach++;
                    for (int d : {-w2, w2, -1, 1}) if (in[v + d] && !vis[v + d]) vis[v + d] = 1, st.push_back(v + d);
                }
            }
            bool tr = s >= 0 && reach == cnt - 1;
            CHK(got == tr);
            CHK(!conn_tab.ok4[m] || tr);
            (tr ? yes : no)++;
            tabno += tr && !conn_tab.ok4[m];
            if (tr && rng.rnd(3) == 0) cnt--;
            else in[p] = 1;
        }
    }
    CHK(yes > 1000 && no > 1000 && tabno > 10);
    cout << "ok snippets grid_connect " << yes << " " << no << " " << tabno << lf;
    return 0;
}
