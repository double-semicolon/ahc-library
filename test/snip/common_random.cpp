#include "base.h"
const ll C = 8;
double play(ll c)
{
    double g = -6.0 * c;
    ll st = 10 + c;
    rep(t, 20)
    {
        ll d = rng.rnd(10), s = min(st, d);
        g += 10 * s;
        st -= s;
        g -= st;
        if (st < 5) st += 10, g -= 60;
    }
    return g + 5 * st;
}
ll same(ll K)
{
#include "pattern/common_random_0.inc"
    return bc;
}
ll diff(ll K)
{
    vector<double> sc(C, 0);
    rep(k, K) rep(c, C) sc[c] += play(c);
    return max_element(sc.begin(), sc.end()) - sc.begin();
}
int main(int argc, char** argv)
{
    rng.seed(1225);
    bool bench = argc > 1;
    ll big = bench ? 2000000 : 20000;
    vector<double> tr(C, 0);
    rep(k, big)
    {
        ull sd = rng.next() | 1;
        rep(c, C)
        {
            rng.seed(sd);
            tr[c] += play(c);
        }
        rng.seed(sd * 0x9E3779B97F4A7C15ULL | 1);
    }
    for (auto& x : tr) x /= big;
    ll tb = max_element(tr.begin(), tr.end()) - tr.begin();
    if (bench)
    {
        rep(c, C) cout << "true " << c << " " << tr[c] << endl;
    }
    ll trial = bench ? 2000 : 200;
    for (ll K : {10, 30, 100, 300})
    {
        if (!bench && K > 30) break;
        double hs = 0, hd = 0, ls = 0, ld2 = 0;
        rep(q, trial)
        {
            ull a = rng.next();
            ll x = same(K);
            ull b = rng.next();
            if (a == b) return cout << "NG rng" << endl, 1;
            ll y = diff(K);
            if (x < 0 || x >= C) return cout << "NG range" << endl, 1;
            hs += x == tb, hd += y == tb;
            ls += tr[tb] - tr[x], ld2 += tr[tb] - tr[y];
        }
        if (bench) cout << "K " << K << " same " << hs / trial << " loss " << ls / trial << " diff " << hd / trial << " loss " << ld2 / trial << endl;
        if (ls > ld2 * 1.2 + 0.2 * trial) return cout << "NG weak " << K << " " << ls << " " << ld2 << endl, 1;
    }
    cout << "ok" << endl;
    return 0;
}
