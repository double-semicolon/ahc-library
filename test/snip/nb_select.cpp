#include "base.h"
#include "pattern/nb_select_0.inc"
int main()
{
    NbStat t;
    ll a = t.add("a", 1), b = t.add("b", 3), c = t.add("c", 0);
    vll cnt(3);
    rep(i, 100000) cnt[t.pick()]++;
    if (a != 0 || b != 1 || c != 2 || cnt[2] != 0 || abs(cnt[0] - 25000) > 1500)
    {
        cout << "NG pick " << cnt[0] << " " << cnt[1] << " " << cnt[2] << endl;
        return 1;
    }
    for (ll n : {5, 30, 150})
    {
        vector<double> X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        double ini = 0;
        rep(i, n) ini += hypot(X[i] - X[(i + 1) % n], Y[i] - Y[(i + 1) % n]);
        vvll ws = {{20, 80}, {1, 0}, {0, 1}};
        for (vll wt : ws)
        {
            NearRes s = sa_near(X, Y, timer.ms() + 150, 100, 1, 8, wt);
            vll q = s.p;
            sort(all(q));
            rep(i, n) if (q[i] != i)
            {
                cout << "NG perm" << endl;
                return 1;
            }
            double f = 0;
            rep(i, n) f += hypot(X[s.p[i]] - X[s.p[(i + 1) % n]], Y[s.p[i]] - Y[s.p[(i + 1) % n]]);
            bool bad = abs(f - s.len) > 1e-6 || s.len > ini + 1e-9;
            if (n == 150 && s.len > ini * 0.5)
                bad = true;
            rep(k, 2) if (s.ns.ac[k] > s.ns.tr[k] || s.ns.up[k] > s.ns.ac[k] || (wt[k] == 0 && s.ns.tr[k] > 0)) bad = true;
            if (bad)
            {
                cout << "NG sa " << n << " " << wt[0] << " " << f << " " << s.len << " " << ini << endl;
                return 1;
            }
        }
    }
    cout << "ok nb_select" << lf;
}
