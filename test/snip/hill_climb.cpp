#include "base.h"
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
pair<double, vll> h0(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/hill_climb_0.inc"
    return {cur, p};
}
pair<double, vll> h1(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/hill_climb_1.inc"
    return {cur, p};
}
int main()
{
    rng.seed(1225);
    rep(tc, 3)
    {
        ll n = tc == 0 ? 5 : tc == 1 ? 30 : 100;
        vector<double> X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        vll id(n);
        iota(id.begin(), id.end(), 0);
        double st = len(X, Y, id);
        rep(k, 2)
        {
            auto [cur, p] = k == 0 ? h0(n, X, Y, 100) : h1(n, X, Y, 100);
            if (!perm(p)) return cout << "NG perm" << endl, 1;
            double r = len(X, Y, p);
            if (abs(r - cur) > 1e-6) return cout << "NG cur " << r << " " << cur << endl, 1;
            if (r > st + 1e-9) return cout << "NG worse" << endl, 1;
            if (n >= 30 && r > st * 0.8) return cout << "NG weak " << k << " " << r << " " << st << endl, 1;
        }
    }
    cout << "ok" << endl;
    return 0;
}
