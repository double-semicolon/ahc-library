#include "base.h"
#include "pattern/coord_grid_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll l = rng.rnd(0, 60), g = rng.rnd(1, 12), n = rng.rnd(0, 40);
        vector<array<ll, 3>> p(n);
        rep(k, n) p[k] = {rng.rnd(0, l), rng.rnd(0, l), rng.rnd(-5, 5)};
        if (it % 5 == 0 && n)
            p[0][0] = l, p[0][1] = l;
        vvll c = cells(p, l, g);
        if ((ll)c.size() != g)
            fail("size");
        vvll cnt(l + 1, vll(l + 1));
        ll tot = 0;
        rep(i, g) rep(j, g)
        {
            array<ll, 4> b = box(i, j, l, g);
            ll s = 0;
            rep(k, n) if (b[0] <= p[k][0] && p[k][0] <= b[2] && b[1] <= p[k][1] && p[k][1] <= b[3]) s += p[k][2];
            if (s != c[i][j])
                fail("sum");
            tot += s;
            for (ll y = b[1]; y <= b[3]; y++)
                for (ll x = b[0]; x <= b[2]; x++)
                    cnt[y][x]++;
        }
        ll all = 0;
        rep(k, n) all += p[k][2];
        if (tot != all)
            fail("total");
        rep(y, l + 1) rep(x, l + 1) if (cnt[y][x] != 1) fail("cover");
    }
    cout << "ok" << endl;
}
