#include "base.h"
#include "pattern/accept_price_0.inc"
double nrm()
{
    double u = rng.rnd01(), v = rng.rnd01();
    return sqrt(-2 * log(u + 1e-300)) * cos(2 * acos(-1.0) * v);
}
ll simple(ll n, ll W, const vll& V, const vll& Wt, double A, double B, vll& take)
{
#include "pattern/accept_price_1.inc"
    return got;
}
ll est(ll n, ll W, const vll& V, const vll& Wt, double K, vll& take)
{
#include "pattern/accept_price_2.inc"
    return got;
}
double upper(ll n, ll W, const vll& V, const vll& Wt)
{
    vll id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](ll x, ll y) { return V[x] * Wt[y] > V[y] * Wt[x]; });
    double r = 0;
    ll cap = W;
    for (ll i : id)
    {
        if (Wt[i] <= cap) cap -= Wt[i], r += V[i];
        else
        {
            r += (double)V[i] * cap / Wt[i];
            break;
        }
    }
    return r;
}
bool valid(ll n, ll W, const vll& V, const vll& Wt, const vll& take, ll got)
{
    ll w = 0, v = 0;
    rep(i, n) if (take[i]) w += Wt[i], v += V[i];
    return w <= W && v == got;
}
int main(int argc, char** argv)
{
    rng.seed(1225);
    bool bench = argc > 1;
    ll tcs = bench ? 300 : 40, n = 1000;
    vector<pair<double, double>> ps = {{0, 0}, {1, 0}, {1.5, 0}, {2, 0}, {2.5, 0}, {3, 0}, {2, 0.5}, {2.5, 0.5}, {3, 0.5}, {3, 1}, {4, 1}, {5, 1}};
    vector<double> ks = {0.8, 0.9, 1.0, 1.1, 1.2};
    vector<double> rs(ps.size(), 0), re(ks.size(), 0);
    rep(tc, tcs)
    {
        vll V(n), Wt(n);
        double sc = exp(rng.rnd01() * 4 - 2), fr = 0.05 + 0.35 * rng.rnd01();
        ll tot = 0;
        rep(i, n)
        {
            Wt[i] = rng.rnd(1, 101);
            V[i] = max(1LL, (ll)(Wt[i] * 100 * sc * exp(0.7 * nrm())));
            tot += Wt[i];
        }
        ll W = tot * fr;
        double up = upper(n, W, V, Wt);
        vll take(n);
        rep(k, ps.size())
        {
            ll g = simple(n, W, V, Wt, ps[k].fi, ps[k].se, take);
            if (!valid(n, W, V, Wt, take, g) || g > up + 1e-6) return cout << "NG simple" << endl, 1;
            rs[k] += g / up;
        }
        rep(k, ks.size())
        {
            ll g = est(n, W, V, Wt, ks[k], take);
            if (!valid(n, W, V, Wt, take, g) || g > up + 1e-6) return cout << "NG est" << endl, 1;
            re[k] += g / up;
        }
    }
    if (bench)
    {
        rep(k, ps.size()) cout << "simple A " << ps[k].fi << " B " << ps[k].se << " : " << rs[k] / tcs << endl;
        rep(k, ks.size()) cout << "est K " << ks[k] << " : " << re[k] / tcs << endl;
    }
    if (re[2] < rs[0] * 1.1) return cout << "NG weak " << re[2] / tcs << " " << rs[0] / tcs << endl, 1;
    cout << "ok" << endl;
    return 0;
}
