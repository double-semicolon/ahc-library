#include "grid/bitboard.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 200000)
    {
        ull m = rng.next() & rng.next(), s = rng.next() & rng.next() & rng.next() & rng.next();
        if (it % 3 == 0) m |= rng.next();
        if (it % 5 == 0) m = ~0ULL;
        if (it % 7 == 0) s = 1ULL << rng.rnd(64);
        ull br = s & m;
        rep(q, 64) br |= (br << 1 | br >> 1) & m;
        CHK(row_fill(s, m) == br);
    }
    rep(it, 4000)
    {
        int h = it < 20 ? 64 : rng.rnd(1, 13), w = it < 20 ? 64 : (it % 4 == 0 ? 64 : rng.rnd(1, 13));
        int pw = rng.rnd(1, 5);
        vector<vector<int>> g(h, vector<int>(w)), sd(h, vector<int>(w));
        BitBoard m(h, w), s(h, w);
        rep(r, h) rep(c, w)
        {
            g[r][c] = rng.rnd(pw + 1) != 0;
            sd[r][c] = rng.rnd(h * w / 2 + 1) == 0;
            if (g[r][c]) m.set(r, c);
            if (sd[r][c]) s.set(r, c);
        }
        int cnt = 0;
        rep(r, h) rep(c, w)
        {
            cnt += g[r][c];
            CHK(m.get(r, c) == (g[r][c] != 0));
        }
        CHK(m.count() == cnt && m.none() == (cnt == 0));
        BitBoard u = m.up(), d = m.down(), l = m.left(), ri = m.right(), ex = m.expand(), nt = ~m;
        rep(r, h) rep(c, w)
        {
            auto at = [&](int y, int x) { return y >= 0 && y < h && x >= 0 && x < w && g[y][x]; };
            CHK(u.get(r, c) == at(r + 1, c) && d.get(r, c) == at(r - 1, c) && l.get(r, c) == at(r, c + 1) && ri.get(r, c) == at(r, c - 1));
            CHK(ex.get(r, c) == (at(r, c) || at(r + 1, c) || at(r - 1, c) || at(r, c + 1) || at(r, c - 1)));
            CHK(nt.get(r, c) == !at(r, c));
        }
        rep(r, h) CHK((nt.a[r] & ~nt.full) == 0 && (ri.a[r] & ~ri.full) == 0 && (ex.a[r] & ~ex.full) == 0);
        CHK((m & s).count() + (m | s).count() == m.count() + s.count() && ((m ^ s) ^ s) == m);
        vector<vector<int>> vis(h, vector<int>(w, 0));
        vector<pll> st;
        rep(r, h) rep(c, w) if (g[r][c] && sd[r][c]) vis[r][c] = 1, st.push_back({r, c});
        const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
        auto dfs = [&]() {
            while (!st.empty())
            {
                auto [y, x] = st.back();
                st.pop_back();
                rep(k, 4)
                {
                    ll ny = y + R4[k], nx = x + C4[k];
                    if (ny < 0 || ny >= h || nx < 0 || nx >= w || !g[ny][nx] || vis[ny][nx]) continue;
                    vis[ny][nx] = 1;
                    st.push_back({ny, nx});
                }
            }
        };
        dfs();
        BitBoard f = s.flood(m);
        rep(r, h) rep(c, w) CHK(f.get(r, c) == (vis[r][c] != 0));
        int k = 0;
        rep(r, h) rep(c, w) vis[r][c] = 0;
        rep(r, h) rep(c, w) if (g[r][c] && !vis[r][c])
        {
            k++;
            vis[r][c] = 1;
            st.push_back({r, c});
            dfs();
        }
        CHK(m.comps() == k && m.connected() == (k <= 1));
        m.flip(0, 0);
        CHK(m.get(0, 0) != (g[0][0] != 0));
        m.reset(0, 0);
        CHK(!m.get(0, 0));
    }
    {
        int h = 20, w = 21;
        BitBoard m(h, w), s(h, w);
        rep(r, h) rep(c, w) if (r % 2 == 0 || c == ((r / 2) % 2 == 0 ? w - 1 : 0)) m.set(r, c);
        s.set(h - 2, 0);
        CHK(s.flood(m) == m && m.connected() && m.comps() == 1);
    }
    cout << "ok bitboard" << lf;
    return 0;
}
