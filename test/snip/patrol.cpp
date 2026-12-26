#include "base.h"
#include "pattern/patrol_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
double sim(const vll &s, const vvll &d, const vll &w)
{
    ll n = w.size(), m = s.size();
    vll last(n, -1);
    ll t = 0, T = 0;
    rep(k, m) T += d[s[k]][s[(k + 1) % m]];
    double c = 0;
    rep(cy, 2) rep(k, m)
    {
        last[s[k]] = t;
        ll g = d[s[k]][s[(k + 1) % m]];
        rep(q, g)
        {
            if (cy == 1)
                rep(v, n) c += w[v] * (t - last[v] + 0.5);
            t++;
        }
    }
    return c / T;
}
int main()
{
    rep(tc, 200)
    {
        ll n = rng.rnd(2, 9);
        vll x(n), y(n), w(n);
        set<pll> us;
        rep(i, n)
        {
            do
                x[i] = rng.rnd(12), y[i] = rng.rnd(12);
            while (us.count({x[i], y[i]}));
            us.insert({x[i], y[i]});
            w[i] = rng.rnd(1, 300);
        }
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = abs(x[i] - x[j]) + abs(y[i] - y[j]);
        vll s = pt_build(d, w, rng.rnd(0, 4));
        vll cnt(n);
        for (ll v : s)
            cnt[v]++;
        rep(i, n) if (cnt[i] < 1) fail("build");
        double a = pt_cost(s, d, w), b = sim(s, d, w);
        if (abs(a - b) > 1e-6 * max(1.0, b))
            fail("cost");
        vvll nr(n);
        rep(i, n)
        {
            rep(j, n) if (j != i) nr[i].push_back(j);
            sort(nr[i].begin(), nr[i].end(), [&](ll p, ll q) { return d[i][p] < d[i][q]; });
            nr[i].resize(min<ll>(4, n - 1));
        }
        if (tc < 40)
        {
            pt_sa(s, d, w, nr, timer.ms() + 15, a * 0.01, a * 0.0001);
            double e = pt_cost(s, d, w), f = sim(s, d, w);
            if (abs(e - f) > 1e-6 * max(1.0, f))
                fail("cost2");
            if (e > a + 1e-9)
                fail("worse");
            vll c2(n);
            for (ll v : s)
                c2[v]++;
            rep(i, n) if (c2[i] < 1) fail("lost");
        }
    }
    {
        vvll d = {{0, 3}, {3, 0}};
        vll w = {2, 5};
        double a = pt_cost({0, 1}, d, w);
        if (abs(a - (2 * 36 + 5 * 36) / 12.0) > 1e-9)
            fail("hand");
    }
    cout << "ok" << endl;
    return 0;
}
