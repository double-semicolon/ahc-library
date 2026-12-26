#include "base.h"
#include "pattern/tsp_2opt_0.inc"
#include "pattern/tsp_2opt_1.inc"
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
    ll hit = 0, tot = 0;
    rep(it, 60)
    {
        ll n = rng.rnd(1, 9);
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(100), y[i] = rng.rnd(100);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
        vll p(n);
        iota(p.begin(), p.end(), 0);
        ll opt = INF;
        do
        {
            if (p[0] == 0)
                opt = min(opt, calc(d, p));
        } while (next_permutation(p.begin(), p.end()));
        iota(p.begin(), p.end(), 0);
        rep(i, 1, n) swap(p[i], p[rng.rnd(i, n)]);
        ll before = calc(d, p);
        two_opt(p, d);
        vll c = p;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) fail("perm");
        if (p[0] != 0 || calc(d, p) > before || calc(d, p) < opt)
            fail("range");
        rep(l, 1, n) rep(r, l + 1, n)
        {
            vll q = p;
            reverse(q.begin() + l, q.begin() + r + 1);
            if (calc(d, q) < calc(d, p))
                fail("not local");
        }
        ll mid = calc(d, p);
        two_opt_sa(p, d, timer.ms() + 10, 20, 0.5);
        c = p;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) fail("perm sa");
        if (p[0] != 0 || calc(d, p) > mid || calc(d, p) < opt)
            fail("range sa");
        tot++;
        hit += calc(d, p) == opt;
    }
    cout << "opt " << hit << "/" << tot << endl;
    if (hit * 10 < tot * 8)
        fail("weak");
    cout << "ok" << endl;
}
