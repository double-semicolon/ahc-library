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
pair<double, vll> s0(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/sa_accept_0.inc"
    return {best, bp};
}
pair<double, vll> s1(ll n, const vector<double>& X, const vector<double>& Y, double TL)
{
    timer.reset();
#include "pattern/sa_accept_1.inc"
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
            auto [best, bp] = k == 0 ? s0(n, X, Y, 120) : s1(n, X, Y, 120);
            if (!perm(bp)) return cout << "NG perm" << endl, 1;
            double r = len(X, Y, bp);
            if (abs(r - best) > 1e-6) return cout << "NG best " << r << " " << best << endl, 1;
            if (n == 8 && r > opt + 1e-6) return cout << "NG opt " << k << " " << r << " " << opt << endl, 1;
            if (n > 8 && r > st * 0.5) return cout << "NG weak " << k << " " << r << " " << st << endl, 1;
        }
    }
    cout << "ok" << endl;
    return 0;
}
