#include "base.h"
#include "pattern/compare_only_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 3000)
    {
        ll n = rng.rnd(0, 60);
        vll v(n);
        rep(i, n) v[i] = it % 3 ? rng.rnd(1000000) : rng.rnd(5);
        ll q = 0, c = 0;
        vll a = bsort(n, [&](ll x, ll y)
                      { c++; return v[x] < v[y]; }, q);
        if ((ll)a.size() != n)
            fail("size");
        vll s = a;
        sort(s.begin(), s.end());
        rep(i, n) if (s[i] != i) fail("perm");
        rep(i, n - 1) if (v[a[i]] > v[a[i + 1]]) fail("order");
        ll lg = 0;
        while ((1LL << lg) < n)
            lg++;
        if (q != c || q > n * lg)
            fail("count");
    }
    cout << "ok" << endl;
}
