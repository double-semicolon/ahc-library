#include "base.h"
#include "pattern/nb_grid_0.inc"

GridSA gen(ll h, ll w, ll c, ll pen, bool flat)
{
    GridSA sa(h, w, c, pen);
    vector<array<ll, 2>> ce(c * 3);
    for (auto& e : ce)
        e = {rng.rnd(h), rng.rnd(w)};
    rep(i, h) rep(j, w) rep(v, c)
    {
        ll m = INF;
        rep(k, 3) chmin(m, abs(i - ce[v * 3 + k][0]) + abs(j - ce[v * 3 + k][1]));
        sa.a[sa.id(i, j) * c + v] = flat ? rng.rnd(100) : m * 10 + rng.rnd(60);
    }
    rep(i, h) rep(j, w) sa.g[sa.id(i, j)] = rng.rnd(c);
    return sa;
}

int main()
{
    rep(tc, 300)
    {
        ll h = rng.rnd(1, 7), w = rng.rnd(1, 7), c = rng.rnd(2, 5);
        GridSA sa = gen(h, w, c, rng.rnd(0, 50), true);
        ll cost = sa.full();
        rep(it, 200)
        {
            ll p = sa.id(rng.rnd(h), rng.rnd(w));
            if (rng.rnd(2))
            {
                ll v = rng.rnd(c - 1);
                if (v >= sa.g[p])
                    v++;
                assert(v != sa.g[p] && v < c);
                ll d = sa.loc(p, v) - sa.loc(p, sa.g[p]);
                sa.g[p] = v;
                cost += d;
            }
            else
            {
                ll q = p + sa.dp[rng.rnd(4)];
                if (sa.g[q] < 0 || sa.g[q] == sa.g[p])
                    continue;
                ll d = -(sa.loc(p, sa.g[p]) + sa.loc(q, sa.g[q]));
                swap(sa.g[p], sa.g[q]);
                d += sa.loc(p, sa.g[p]) + sa.loc(q, sa.g[q]);
                cost += d;
            }
            if (cost != sa.full())
            {
                cout << "NG diff " << tc << " " << it << endl;
                return 1;
            }
        }
    }
    ll mode[4][2] = {{60, 30}, {100, 0}, {0, 100}, {0, 0}};
    rep(m, 4)
    {
        GridSA sa = gen(20, 20, 5, 20, false);
        sa.pc = mode[m][0];
        sa.ps = mode[m][1];
        vector<ll> c0(5), c1(5);
        rep(i, 20) rep(j, 20) c0[sa.g[sa.id(i, j)]]++;
        ll ini = sa.full();
        ll it = sa.anneal(timer.ms() + 250, 30, 1);
        rep(i, 20) rep(j, 20)
        {
            ll v = sa.g[sa.id(i, j)];
            assert(0 <= v && v < 5);
            c1[v]++;
        }
        rep(i, 22) assert(sa.g[i] == -1 && sa.g[21 * 22 + i] == -1 && sa.g[i * 22] == -1 && sa.g[i * 22 + 21] == -1);
        if (sa.cost != sa.full() || it < 1000)
        {
            cout << "NG cost " << m << " " << sa.cost << " " << sa.full() << " " << it << endl;
            return 1;
        }
        if (m == 3 && c0 != c1)
        {
            cout << "NG swap count" << endl;
            return 1;
        }
        if (m == 3 ? sa.cost >= ini : sa.cost * 10 >= ini * 8)
        {
            cout << "NG improve " << m << " " << ini << " " << sa.cost << endl;
            return 1;
        }
    }
    {
        GridSA sa = gen(1, 1, 2, 5, true);
        sa.anneal(timer.ms() + 20, 30, 1);
        assert(sa.cost == sa.full());
        GridSA sb = gen(1, 8, 3, 5, true);
        sb.anneal(timer.ms() + 20, 30, 1);
        assert(sb.cost == sb.full());
    }
    cout << "ok nb_grid" << lf;
}
