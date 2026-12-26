#include "sa/sa.h"
double len(const vector<double>& X, const vector<double>& Y, const vll& p)
{
    ll n = p.size();
    double s = 0;
    rep(i, n) s += sqrt((X[p[i]] - X[p[(i + 1) % n]]) * (X[p[i]] - X[p[(i + 1) % n]]) + (Y[p[i]] - Y[p[(i + 1) % n]]) * (Y[p[i]] - Y[p[(i + 1) % n]]));
    return s;
}
bool perm(vll p)
{
    sort(p.begin(), p.end());
    rep(i, p.size()) if (p[i] != i) return false;
    return true;
}
pair<double, vll> s0(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/sa_basic_0.inc"
    return {best, bp};
}
pair<ll, vll> s1(ll n, const vll& w, const vll& v, ll C, double TL)
{
    timer.reset();
#include "pattern/sa_basic_1.inc"
    return {best, bx};
}
pair<double, vll> s2(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/sa_basic_2.inc"
    return {best, bp};
}
int main()
{
    rng.seed(1225);
    rep(tc, 4)
    {
        ll n = tc < 2 ? 8 : 150;
        vector<double> X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        vll id(n);
        iota(id.begin(), id.end(), 0);
        double st = len(X, Y, id), opt = 1e18;
        if (n == 8)
        {
            vll q = id;
            do chmin(opt, len(X, Y, q));
            while (next_permutation(q.begin() + 1, q.end()));
        }
        rep(k, 2)
        {
            auto [best, bp] = k == 0 ? s0(n, X, Y, 120) : s2(n, X, Y, 120);
            if (!perm(bp)) return cout << "NG perm" << endl, 1;
            double r = len(X, Y, bp);
            if (abs(r - best) > 1e-6) return cout << "NG best " << r << " " << best << endl, 1;
            if (n == 8 && r > opt + 1e-6) return cout << "NG opt " << k << " " << r << " " << opt << endl, 1;
            if (n > 8 && r > st * 0.5) return cout << "NG weak " << k << " " << r << " " << st << endl, 1;
        }
    }
    rep(tc, 4)
    {
        ll n = tc < 2 ? 14 : 100;
        vll w(n), v(n);
        rep(i, n) w[i] = rng.rnd(1, 100), v[i] = rng.rnd(1, 1001);
        ll C = 0;
        rep(i, n) C += w[i];
        C /= 3;
        vll dp(C + 1, 0);
        rep(i, n) for (ll c = C; c >= w[i]; c--) chmax(dp[c], dp[c - w[i]] + v[i]);
        ll opt = dp[C];
        auto [best, bx] = s1(n, w, v, C, 120);
        ll sw = 0, sv = 0;
        rep(i, n) if (bx[i]) sw += w[i], sv += v[i];
        if (sw > C || sv != best) return cout << "NG knap " << sw << " " << sv << " " << best << endl, 1;
        if (n == 14 && best != opt) return cout << "NG knap opt " << best << " " << opt << endl, 1;
        if (best * 10 < opt * 8) return cout << "NG knap weak " << best << " " << opt << endl, 1;
        cerr << "knap " << n << " " << best << " / " << opt << endl;
    }
    cout << "ok" << endl;
    return 0;
}
