#include "base.h"
pair<ll, vll> bk(ll n, ll T, const vll& D, const vll& P)
{
#include "pattern/reverse_0.inc"
    return {got, at};
}
pair<ll, vll> fw(ll n, ll T, const vll& D, const vll& P)
{
#include "pattern/reverse_1.inc"
    return {got, at};
}
pair<ll, vll> edf(ll n, ll T, const vll& D, const vll& P)
{
    vll id(n), at(T, -1);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](ll x, ll y) { return D[x] < D[y]; });
    ll t = 0, got = 0;
    for (ll i : id)
        if (t < T && D[i] > t) at[t++] = i, got += P[i];
    return {got, at};
}
pair<ll, vll> rate(ll n, ll T, const vll& D, const vll& P)
{
    vll at(T, -1), used(n, 0);
    ll got = 0;
    rep(t, T)
    {
        ll b = -1;
        double bs = -1;
        rep(i, n) if (!used[i] && D[i] > t)
        {
            double s = (double)P[i] / (D[i] - t);
            if (s > bs) bs = s, b = i;
        }
        if (b < 0) continue;
        used[b] = 1, at[t] = b, got += P[b];
    }
    return {got, at};
}
ll brute(ll n, ll T, const vll& D, const vll& P)
{
    ll r = 0;
    rep(m, 1LL << n)
    {
        vll d;
        ll s = 0;
        rep(i, n) if (m >> i & 1) d.pub(D[i]), s += P[i];
        sort(d.begin(), d.end());
        bool ok = (ll)d.size() <= T;
        rep(k, d.size()) if (d[k] <= k) ok = false;
        if (ok) chmax(r, s);
    }
    return r;
}
bool valid(ll n, ll T, const vll& D, const vll& P, ll got, const vll& at)
{
    vll used(n, 0);
    ll s = 0;
    rep(t, T)
    {
        ll i = at[t];
        if (i < 0) continue;
        if (i >= n || used[i] || D[i] <= t) return false;
        used[i] = 1, s += P[i];
    }
    return s == got;
}
int main(int argc, char** argv)
{
    rng.seed(1225);
    bool bench = argc > 1;
    rep(tc, 300)
    {
        ll n = rng.rnd(1, 11), T = rng.rnd(1, 7);
        vll D(n), P(n);
        rep(i, n) D[i] = rng.rnd(1, T + 2), P[i] = rng.rnd(1, 20);
        auto [g, at] = bk(n, T, D, P);
        auto [g2, at2] = fw(n, T, D, P);
        if (!valid(n, T, D, P, g, at) || !valid(n, T, D, P, g2, at2)) return cout << "NG valid" << endl, 1;
        ll b = brute(n, T, D, P);
        if (g != b) return cout << "NG opt " << g << " " << b << endl, 1;
        if (g2 > b) return cout << "NG fw" << endl, 1;
    }
    for (ll n : {1000, 2000, 4000})
    {
        ll T = 1000, tcs = bench ? 100 : 3;
        double sb = 0, sf = 0, se2 = 0, sr = 0;
        rep(tc, tcs)
        {
            vll D(n), P(n);
            rep(i, n) D[i] = rng.rnd(1, T + 1), P[i] = rng.rnd(1, 1001);
            auto [g, at] = bk(n, T, D, P);
            auto [g2, at2] = fw(n, T, D, P);
            auto [g3, at3] = edf(n, T, D, P);
            auto [g4, at4] = rate(n, T, D, P);
            if (!valid(n, T, D, P, g, at) || !valid(n, T, D, P, g2, at2) || !valid(n, T, D, P, g3, at3) || !valid(n, T, D, P, g4, at4)) return cout << "NG valid2" << endl, 1;
            if (g2 > g || g3 > g || g4 > g) return cout << "NG order" << endl, 1;
            sb += g, sf += g2, se2 += g3, sr += g4;
        }
        if (bench) cout << "n " << n << " bk " << sb / tcs << " fw " << sf / tcs << " " << sf / sb << " edf " << se2 / tcs << " " << se2 / sb << " rate " << sr / tcs << " " << sr / sb << endl;
    }
    cout << "ok" << endl;
    return 0;
}
