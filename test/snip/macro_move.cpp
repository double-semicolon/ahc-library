#include "base.h"
#include "pattern/macro_move_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll h = rng.rnd(1, 8), w = rng.rnd(1, 8), lim = rng.rnd(0, 6);
        vs g(h, string(w, '.'));
        rep(y, h) rep(x, w)
        {
            ll r = rng.rnd(10);
            g[y][x] = r < 2 ? '#' : r < 4 ? 'a' : r < 5 ? 'b' : '.';
        }
        ll sy = rng.rnd(h), sx = rng.rnd(w);
        if (g[sy][sx] == '#')
            g[sy][sx] = it % 2 ? 'a' : '.';
        const ll INF = 1e9;
        vvll d(h, vll(w, INF));
        d[sy][sx] = 0;
        rep(z, h * w + 1) rep(y, h) rep(x, w)
        {
            if (d[y][x] == INF || (g[y][x] == 'a' && !(y == sy && x == sx)))
                continue;
            ll dy[4] = {-1, 1, 0, 0}, dx[4] = {0, 0, -1, 1};
            rep(k, 4)
            {
                ll ny = y + dy[k], nx = x + dx[k];
                if (ny < 0 || ny >= h || nx < 0 || nx >= w || g[ny][nx] == '#')
                    continue;
                d[ny][nx] = min(d[ny][nx], d[y][x] + 1);
            }
        }
        vll all;
        rep(y, h) rep(x, w) if (g[y][x] == 'a' && !(y == sy && x == sx) && d[y][x] < INF) all.push_back(d[y][x]);
        sort(all.begin(), all.end());
        vector<Mv> r = macro(g, sy, sx, 'a', lim);
        if ((ll)r.size() != min(lim, (ll)all.size()))
            fail("count");
        set<pll> seen;
        rep(i, r.size())
        {
            const Mv &m = r[i];
            if (m.t != all[i] || (ll)m.op.size() != m.t || g[m.y][m.x] != 'a' || d[m.y][m.x] != m.t)
                fail("dist");
            if (!seen.insert({m.y, m.x}).second)
                fail("dup");
            ll y = sy, x = sx;
            rep(j, m.op.size())
            {
                char c = m.op[j];
                y += c == 'D' ? 1 : c == 'U' ? -1 : 0, x += c == 'R' ? 1 : c == 'L' ? -1 : 0;
                if (y < 0 || y >= h || x < 0 || x >= w || g[y][x] == '#')
                    fail("wall");
                if (j + 1 < (ll)m.op.size() && g[y][x] == 'a')
                    fail("through");
            }
            if (y != m.y || x != m.x)
                fail("end");
        }
    }
    cout << "ok" << endl;
}
