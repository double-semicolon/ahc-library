#include "ds/weighted_pick.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void t0(vector<double> w, ll j)
{
    ll n = w.size();
#include "src/ds/weighted_pick_0.inc"
    if (i1 < 0 || i1 >= n || w[i1] <= 0) fail("0 i1");
    w[i1] = 0.5;
    w[j] += 1.0;
    if (abs(x - w[j]) > 1e-9) fail("0 get");
    if (abs(tot - accumulate(w.begin(), w.end(), 0.0)) > 1e-9) fail("0 total");
    if (i2 < 0 || i2 >= n || w[i2] <= 0) fail("0 i2");
}

int main()
{
    rep(it, 3000)
    {
        ll n = rng.rnd(1, 12);
        vector<double> w(n);
        for (double &x : w) x = rng.rnd(3) ? rng.rnd01() : 0;
        w[rng.rnd(n)] = 1;
        t0(w, rng.rnd(n));
    }
    {
        WeightedPick<ll> wp(10);
        for (ll i : {2, 5, 7}) wp.set(i, 1);
        if (wp.find(0) != 2 || wp.find(1) != 5 || wp.find(2) != 7) fail("kth");
    }
    cout << "ok" << endl;
}
