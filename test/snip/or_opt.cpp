#include "base.h"
#include "pattern/or_opt_0.inc"
#include "pattern/or_opt_1.inc"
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
void perm(const vll &p)
{
    vll c = p;
    sort(c.begin(), c.end());
    rep(i, (ll)p.size()) if (c[i] != i) fail("perm");
    if (!p.empty() && p[0] != 0)
        fail("start");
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
        or_opt(p, d);
        perm(p);
        ll now = calc(d, p);
        if (now > before || now < opt)
            fail("range");
        rep(l, 1, n) rep(w, 1, 4)
        {
            ll r = l + w - 1;
            if (r >= n)
                break;
            vll seg(p.begin() + l, p.begin() + r + 1), rest;
            rep(i, n) if (i < l || i > r) rest.push_back(p[i]);
            rep(k, 1, (ll)rest.size() + 1) rep(f, 2)
            {
                vll q = rest, sg = seg;
                if (f)
                    reverse(sg.begin(), sg.end());
                q.insert(q.begin() + k, sg.begin(), sg.end());
                if (calc(d, q) < now)
                    fail("not local");
            }
        }
        route_sa(p, d, timer.ms() + 10, 20, 0.5);
        perm(p);
        if (calc(d, p) > now || calc(d, p) < opt)
            fail("range sa");
        tot++;
        hit += calc(d, p) == opt;
    }
    cout << "opt " << hit << "/" << tot << endl;
    if (hit * 10 < tot * 8)
        fail("weak");
    cout << "ok" << endl;
}
