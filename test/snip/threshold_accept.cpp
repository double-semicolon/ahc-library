#include "base.h"
struct FT
{
    ll c = 0;
    double ms() { return 256.0 * c++; }
};
double len(const vector<double>& X, const vector<double>& Y, const vll& p)
{
    ll n = p.size();
    double s = 0;
    rep(i, n) s += hypot(X[p[i]] - X[p[(i + 1) % n]], Y[p[i]] - Y[p[(i + 1) % n]]);
    return s;
}
bool perm(vll p)
{
    sort(p.begin(), p.end());
    rep(i, p.size()) if (p[i] != i) return false;
    return true;
}
pair<double, vll> s0(ll n, const vector<double>& X, const vector<double>& Y, double TL, double TH)
{
    FT timer;
#include "pattern/threshold_accept_0.inc"
    return {best, bp};
}
pair<double, vll> s1(ll n, const vector<double>& X, const vector<double>& Y, double TL, double H0, double H1)
{
    FT timer;
#include "pattern/threshold_accept_1.inc"
    return {best, bp};
}
pair<double, vll> sa(ll n, const vector<double>& X, const vector<double>& Y, double TL, double T0, double T1)
{
    FT timer;
    auto dist = [&](ll a, ll b)
    {
        double dx = X[a] - X[b], dy = Y[a] - Y[b];
        return sqrt(dx * dx + dy * dy);
    };
    vll p(n);
    iota(p.begin(), p.end(), 0);
    double cur = 0;
    rep(i, n) cur += dist(p[i], p[(i + 1) % n]);
    vll bp = p;
    double best = cur, T = T0;
    ll it = 0;
    while (true)
    {
        if ((it & 255) == 0)
        {
            double pr = timer.ms() / TL;
            if (pr >= 1) break;
            T = T0 * pow(T1 / T0, pr);
        }
        it++;
        ll i = rng.rnd(n), j = rng.rnd(n);
        if (i > j) swap(i, j);
        if (i == j) continue;
        ll a = p[i], b = p[i + 1], c = p[j], e = p[(j + 1) % n];
        double d = dist(a, c) + dist(b, e) - dist(a, b) - dist(c, e);
        if (d <= 0 || rng.rnd01() < exp(-d / T))
        {
            reverse(p.begin() + i + 1, p.begin() + j + 1);
            cur += d;
            if (cur < best) best = cur, bp = p;
        }
    }
    return {best, bp};
}
int main(int argc, char** argv)
{
    rng.seed(1225);
    bool bench = argc > 1;
    ll tcs = bench ? 5 : 2, n = bench ? 500 : 120;
    double IT = bench ? atof(argv[1]) : 300000;
    vector<vector<double>> XS, YS;
    rep(tc, tcs)
    {
        vector<double> X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        XS.pub(X), YS.pub(Y);
    }
    auto run = [&](ll kind, double a, double b) -> double
    {
        double s = 0;
        rep(tc, tcs)
        {
            auto [best, bp] = kind == 0 ? s0(n, XS[tc], YS[tc], IT, a) : kind == 1 ? s1(n, XS[tc], YS[tc], IT, a, b) : sa(n, XS[tc], YS[tc], IT, a, b);
            if (!perm(bp)) return -1;
            if (abs(len(XS[tc], YS[tc], bp) - best) > 1e-6) return -1;
            s += best;
        }
        return s / tcs;
    };
    double hc = run(0, 0, 0), b0 = run(0, bench ? 40 : 20, 0), b1 = run(1, 30, 0), bs = run(2, 30, 1);
    if (hc < 0 || b0 < 0 || b1 < 0 || bs < 0) return cout << "NG valid" << endl, 1;
    if (!bench && (b0 > hc * 1.02 || b1 > hc * 1.02)) return cout << "NG weak " << hc << " " << b0 << " " << b1 << endl, 1;
    if (bench)
    {
        cout << "hill " << hc << " sa " << bs << endl;
        rep(k, 3)
        {
            clock_t c0 = clock();
            run(k, 30, k == 2 ? 1 : 0);
            cout << "kind " << k << " ns " << (double)(clock() - c0) / CLOCKS_PER_SEC * 1e9 / IT / tcs << endl;
        }
        for (double th : {5, 10, 20, 40, 80, 160}) cout << "best+ " << th << " : " << run(0, th, 0) << endl;
        for (double h : {10, 20, 30, 45, 60}) cout << "th " << h << "->0 : " << run(1, h, 0) << endl;
        for (double t : {10, 20, 30, 50}) cout << "sa " << t << "->1 : " << run(2, t, 1) << endl;
    }
    cout << "ok" << endl;
    return 0;
}
