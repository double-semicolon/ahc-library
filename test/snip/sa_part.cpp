#include "sa/sa.h"
ll run(const vll& a, double TL, double t0, double t1)
{
    ll n = a.size();
    timer.reset();
#include "src/sa/sa_0.inc"
    ll s = 0;
    rep(i, n) s += bg[i] ? -a[i] : a[i];
    if (abs(s) != best) return -1;
    return best;
}
int main()
{
    rng.seed(20261225);
    rep(tc, 6)
    {
        ll n = 14;
        vll a(n);
        rep(i, n) a[i] = rng.rnd(1, 1000);
        ll opt = INF;
        rep(m, 1 << n)
        {
            ll s = 0;
            rep(i, n) s += (m >> i & 1) ? -a[i] : a[i];
            chmin(opt, abs(s));
        }
        ll got = run(a, 60, 300, 1);
        if (got != opt) return cout << "NG " << got << " " << opt << endl, 1;
    }
    {
        ll n = 200;
        vll a(n);
        rep(i, n) a[i] = rng.rnd(1, 1000000);
        ll got = run(a, 100, 300000, 100);
        if (got < 0 || got > 100000) return cout << "NG big " << got << endl, 1;
    }
    cout << "ok" << endl;
    return 0;
}
