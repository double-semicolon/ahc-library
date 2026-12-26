#include "core/rand_util.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 300)
    {
        ll n = rng.rnd(0, 12);
        vll a(n);
        rep(i, n) a[i] = rng.rnd(5);
        vll b = a;
        shuffle_vec(b);
        vll x = a, y = b;
        sort(x.begin(), x.end());
        sort(y.begin(), y.end());
        if (x != y) fail("shuffle");
        vll p = rand_perm(n);
        sort(p.begin(), p.end());
        rep(i, n) if (p[i] != i) fail("perm");
    }
    {
        map<vll, ll> c;
        rep(i, 24000) c[rand_perm(4)]++;
        if (c.size() != 24) fail("perm kinds");
        for (auto &[k, v] : c) if (v < 800 || v > 1200) fail("perm uniform");
    }
    rep(it, 30)
    {
        ll n = rng.rnd(1, 8);
        vector<double> w(n);
        double s = 0;
        rep(i, n) w[i] = rng.rnd(3) == 0 ? 0.0 : rng.rnd01() * 5 + 0.1;
        rep(i, n) s += w[i];
        if (s == 0) w[0] = s = 1;
        AliasTable al(w);
        vll c1(n, 0), c2(n, 0);
        ll q = 40000;
        rep(i, q) c1[pick_weighted(w)]++, c2[al.pick()]++;
        rep(i, n)
        {
            double e = q * w[i] / s, d = 5 * sqrt(e + 1) + 5;
            if (w[i] == 0 && (c1[i] || c2[i])) fail("zero weight");
            if (abs(c1[i] - e) > d) fail("pick_weighted");
            if (abs(c2[i] - e) > d) fail("alias");
        }
    }
    rep(it, 2000)
    {
        ll n = rng.rnd(1, 400), k = rng.rnd(0, min(n, 60LL) + 1);
        vll r = sample_k(n, k);
        if ((ll)r.size() != k) fail("sample size");
        set<ll> s(r.begin(), r.end());
        if ((ll)s.size() != k) fail("sample dup");
        for (ll x : r) if (x < 0 || x >= n) fail("sample range");
    }
    for (ll n : {10, 400})
    {
        vll c(n, 0);
        ll k = 3, q = 20000 * n / 10;
        rep(i, q) for (ll x : sample_k(n, k)) c[x]++;
        double e = (double)q * k / n;
        rep(i, n) if (abs(c[i] - e) > 6 * sqrt(e)) fail("sample uniform");
    }
    rep(it, 5000)
    {
        ll n = rng.rnd(2, 8);
        auto [a, b] = rand_pair(n);
        if (a == b || a < 0 || b < 0 || a >= n || b >= n) fail("pair");
        auto [l, r] = rand_range(n);
        if (l < 0 || l >= r || r > n) fail("range");
    }
    {
        map<pll, ll> c;
        rep(i, 60000) c[rand_pair(4)]++;
        if (c.size() != 12) fail("pair kinds");
        for (auto &[k, v] : c) if (v < 4500 || v > 5500) fail("pair uniform");
    }
    {
        double s = 0, s2 = 0;
        ll q = 200000;
        rep(i, q)
        {
            double x = rand_normal();
            s += x;
            s2 += x * x;
        }
        if (abs(s / q) > 0.02 || abs(s2 / q - 1) > 0.03) fail("normal");
    }
    cout << "ok" << endl;
}
