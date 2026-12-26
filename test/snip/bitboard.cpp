#include "grid/bitboard.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 2000)
    {
        int h = rng.rnd(1, 12), w = rng.rnd(1, 12);
        vs g(h, string(w, '.'));
        rep(r, h) rep(c, w) if (rng.rnd(3) == 0) g[r][c] = '#';
        int sr = rng.rnd(h), sc = rng.rnd(w);
#include "src/grid/bitboard_0.inc"
        vector<vector<int>> vis(h, vector<int>(w, 0));
        const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
        auto fill = [&](int r0, int c0) {
            int k = 0;
            vector<pll> st = {{r0, c0}};
            vis[r0][c0] = 1;
            while (!st.empty())
            {
                auto [y, x] = st.back();
                st.pop_back();
                k++;
                rep(d, 4)
                {
                    ll ny = y + R4[d], nx = x + C4[d];
                    if (ny < 0 || ny >= h || nx < 0 || nx >= w || g[ny][nx] == '#' || vis[ny][nx]) continue;
                    vis[ny][nx] = 1;
                    st.push_back({ny, nx});
                }
            }
            return k;
        };
        int br = g[sr][sc] == '#' ? 0 : fill(sr, sc);
        CHK(cnt == br);
        rep(r, h) rep(c, w)
        {
            CHK(reach.get(r, c) == (vis[r][c] != 0));
            bool nb = false;
            rep(d, 4)
            {
                ll ny = r + R4[d], nx = c + C4[d];
                if (ny >= 0 && ny < h && nx >= 0 && nx < w && vis[ny][nx]) nb = true;
            }
            CHK(edge.get(r, c) == (g[r][c] == '#' && nb));
        }
        int k = br > 0;
        rep(r, h) rep(c, w) if (g[r][c] != '#' && !vis[r][c]) fill(r, c), k++;
        CHK(parts == k && one == (k <= 1));
    }
    cout << "ok snippets bitboard" << lf;
    return 0;
}
