#include "base.h"
int main()
{
    rng.seed(1225);
    ll n = 100;
    vector<double> X(n), Y(n);
    rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
    {
        auto dist = [&](ll a, ll b)
        {
            double dx = X[a] - X[b], dy = Y[a] - Y[b];
            return sqrt(dx * dx + dy * dy);
        };
        vll p(n);
        iota(p.begin(), p.end(), 0);
#include "pattern/sa_temp_0.inc"
        if (ds.empty() || ds[0] <= 0) return cout << "NG ds" << endl, 1;
        rep(i, 1, ds.size()) if (ds[i - 1] > ds[i]) return cout << "NG sort" << endl, 1;
        if (ds.back() > 4 * 1415) return cout << "NG big" << endl, 1;
        vll q = p;
        sort(q.begin(), q.end());
        rep(i, n) if (q[i] != i || p[i] != i) return cout << "NG changed" << endl, 1;
    }
    {
        double TL = 150;
        timer.reset();
#include "pattern/sa_temp_1.inc"
        double r = 0;
        rep(i, n) r += dist(p[i], p[(i + 1) % n]);
        if (abs(r - cur) > 1e-6) return cout << "NG cur" << endl, 1;
        ll s0 = 0;
        rep(k, 10)
        {
            if (c1[k] > c0[k] || c3[k] > c2[k] || c2[k] > c0[k] || c3[k] > c1[k]) return cout << "NG cnt" << endl, 1;
            s0 += c0[k];
        }
        if (s0 > it || s0 < it * 9 / 10) return cout << "NG total " << s0 << " " << it << endl, 1;
        if (bk < 0 || bk > 9) return cout << "NG bk" << endl, 1;
    }
    cout << "ok" << endl;
    return 0;
}
