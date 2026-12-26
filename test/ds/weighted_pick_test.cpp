#include "ds/weighted_pick.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 1500)
    {
        ll n = rng.rnd(1, 20);
        vll w(n);
        for (ll &x : w) x = rng.rnd(3) ? rng.rnd(0, 6) : 0;
        WeightedPick<ll> wp(it % 2 ? WeightedPick<ll>(w) : WeightedPick<ll>(n));
        if (it % 2 == 0) rep(i, n) wp.set(i, w[i]);
        rep(q, 40)
        {
            ll i = rng.rnd(n);
            if (rng.rnd(2))
            {
                w[i] = rng.rnd(0, 6);
                wp.set(i, w[i]);
            }
            else
            {
                ll d = rng.rnd(0, 4);
                w[i] += d;
                wp.add(i, d);
            }
            ll tot = accumulate(w.begin(), w.end(), 0LL);
            if (wp.total() != tot) fail("total");
            if (wp.get(i) != w[i]) fail("get");
            ll r = 0;
            rep(j, n) rep(c, w[j])
            {
                if (wp.find(r) != j) fail("find");
                r++;
            }
            if (tot == 0)
            {
                if (wp.pick() != -1) fail("pick empty");
            }
            else
            {
                ll p = wp.pick();
                if (p < 0 || p >= n || w[p] == 0) fail("pick zero");
            }
            if (q == 20)
            {
                wp.rebuild();
                if (wp.total() != tot) fail("rebuild");
            }
        }
    }
    {
        WeightedPick<ll> e(0);
        if (e.pick() != -1) fail("n = 0");
    }
    rep(it, 6)
    {
        ll n = it < 3 ? 7 : 50;
        vector<double> w(n);
        for (double &x : w) x = rng.rnd(4) ? rng.rnd01() * 3 : 0;
        WeightedPick<double> wp(w);
        rep(q, 3000)
        {
            ll i = rng.rnd(n);
            w[i] = rng.rnd(4) ? rng.rnd01() * 3 : 0;
            wp.set(i, w[i]);
        }
        w[0] = 1.5;
        wp.set(0, 1.5);
        double tot = accumulate(w.begin(), w.end(), 0.0);
        if (abs(wp.total() - tot) > 1e-6) fail("double total");
        ll T = 200000;
        vll cnt(n, 0);
        rep(q, T)
        {
            ll p = wp.pick();
            if (p < 0 || p >= n) fail("double range");
            cnt[p]++;
        }
        rep(i, n)
        {
            if (w[i] == 0 && cnt[i] > 0) fail("double zero picked");
            double ex = T * w[i] / tot, sd = sqrt(ex * (1 - w[i] / tot)) + 1;
            if (abs(cnt[i] - ex) > 6 * sd) fail("double freq");
        }
    }
    {
        WeightedPick<double> z(5);
        if (z.pick() != -1) fail("double empty");
        z.set(3, 2.0);
        rep(q, 100) if (z.pick() != 3) fail("double single");
        z.set(3, 0.0);
        z.set(1, 1e-9);
        rep(q, 100) if (z.pick() != 1) fail("double tiny");
    }
    cout << "ok" << endl;
}
