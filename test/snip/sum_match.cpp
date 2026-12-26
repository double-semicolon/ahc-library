#include "base.h"
#include "pattern/sum_match_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rng.rnd(0, 17), mx = it % 3 == 0 ? 20 : it % 3 == 1 ? 1000 : 1000000000000LL;
        vll a(n);
        rep(i, n) a[i] = it % 5 == 4 ? rng.rnd(-mx, mx + 1) : rng.rnd(0, mx + 1);
        ll tot = 0;
        rep(i, n) tot += abs(a[i]);
        ll t = rng.rnd(-tot / 4 - 3, tot + tot / 4 + 4);
        ll bd = INF;
        rep(s, 1LL << n)
        {
            ll x = 0;
            rep(i, n) if (s >> i & 1) x += a[i];
            bd = min(bd, abs(x - t));
        }
        ll r = near_sum(a, t);
        if (r < 0 || r >= 1LL << n)
            fail("range");
        ll x = 0;
        rep(i, n) if (r >> i & 1) x += a[i];
        if (abs(x - t) != bd)
            fail("best");
    }
    vll a(24);
    rep(i, 24) a[i] = rng.rnd(1, 1000000000000LL);
    ll want = 0, t = 0;
    rep(i, 24) if (rng.rnd(2)) want |= 1LL << i, t += a[i];
    ll r = near_sum(a, t), x = 0;
    rep(i, 24) if (r >> i & 1) x += a[i];
    if (x != t)
        fail("n24");
    cout << "ok" << endl;
}
