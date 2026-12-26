#include "base.h"
#include "pattern/near_list_0.inc"
#include "pattern/near_list_1.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll calc(const vvll &d, const vll &p)
{
    ll n = p.size(), s = 0;
    rep(i, n) s += d[p[i]][p[(i + 1) % n]];
    return s;
}
int main()
{
    rep(it, 300)
    {
        ll n = rng.rnd(1, 60), K = rng.rnd(1, 12), R = it % 3 == 0 ? 5 : 1000;
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(R), y[i] = rng.rnd(R);
        vvll d2(n, vll(n));
        rep(i, n) rep(j, n) d2[i][j] = (x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]);
        vvll a = near_sort(d2, K), b = near_grid(x, y, K);
        ll k = min(K, n - 1);
        rep(i, n)
        {
            if ((ll)a[i].size() != k || (ll)b[i].size() != k)
                fail("size");
            vll all_d;
            rep(j, n) if (j != i) all_d.push_back(d2[i][j]);
            sort(all_d.begin(), all_d.end());
            set<ll> sa, sb;
            rep(q, k)
            {
                if (a[i][q] == i || b[i][q] == i)
                    fail("self");
                if (d2[i][a[i][q]] != all_d[q])
                    fail("sort");
                if (d2[i][b[i][q]] != all_d[q])
                    fail("grid");
                sa.insert(a[i][q]), sb.insert(b[i][q]);
            }
            if ((ll)sa.size() != k || (ll)sb.size() != k)
                fail("dup");
        }
    }
    rep(it, 40)
    {
        ll n = rng.rnd(1, 40);
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(1000), y[i] = rng.rnd(1000);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
        vvll nr = near_sort(d, 6);
        vll p(n);
        iota(p.begin(), p.end(), 0);
        rep(i, 1, n) swap(p[i], p[rng.rnd(i, n)]);
        ll before = calc(d, p);
        near_sa(p, d, nr, timer.ms() + 15, 100, 1);
        vll c = p;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) fail("perm");
        if (p[0] != 0)
            fail("start");
        if (calc(d, p) > before)
            fail("worse");
    }
    {
        ll n = 200;
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(10000), y[i] = rng.rnd(10000);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
        vvll nr = near_sort(d, 8);
        vll p(n);
        iota(p.begin(), p.end(), 0);
        ll before = calc(d, p);
        near_sa(p, d, nr, timer.ms() + 300, 200, 4);
        if (calc(d, p) * 2 > before)
            fail("weak");
    }
    cout << "ok" << endl;
    return 0;
}
