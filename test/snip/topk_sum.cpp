#include "ds/topk_sum.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ll naive(vll a, ll k)
{
    sort(a.rbegin(), a.rend());
    ll s = 0;
    rep(i, min<ll>(k, a.size())) s += a[i];
    return s;
}

void t0(vll a, ll k, ll i, ll y)
{
#include "src/ds/topk_sum_0.inc"
    if (s0 != naive(a, k)) fail("0 s0");
    vll c = a;
    c[i] = y;
    if (s1 != naive(c, k)) fail("0 s1");
    if (tk.get() != s0) fail("0 back");
    vll d = a;
    sort(d.rbegin(), d.rend());
    if (k > 0 && b != d[min<ll>(k, d.size()) - 1]) fail("0 border");
}

void t1(vll a, ll V, ll k, ll i, ll y)
{
#include "src/ds/topk_sum_1.inc"
    vll c = a;
    c[i] = y;
    if (s2 != naive(c, k)) fail("1 s2");
    if (s3 != naive(c, 5)) fail("1 s3");
}

int main()
{
    rep(it, 3000)
    {
        ll n = rng.rnd(1, 15), V = rng.rnd(1, 30), k = rng.rnd(0, 10);
        vll a(n);
        for (ll &x : a) x = rng.rnd(V);
        ll i = rng.rnd(n), y = rng.rnd(V);
        t0(a, k, i, y);
        t1(a, V, k, i, y);
    }
    cout << "ok" << endl;
}
