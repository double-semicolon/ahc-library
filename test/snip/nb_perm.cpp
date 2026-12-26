#include "base.h"
#include "pattern/nb_perm_0.inc"
int main()
{
    rep(cs, 40)
    {
        ll n = 5 + rng.rnd(30);
        vector<double> X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        Tour s(X, Y);
        rep(i, n) swap(s.p[i], s.p[rng.rnd(i + 1)]);
        s.cur = s.calc();
        rep(it, 3000)
        {
            ll k = rng.rnd(3);
            double d = 0;
            if (k == 0)
            {
                ll i = rng.rnd(n), j = rng.rnd(n);
                if (i == j)
                    continue;
                d = s.d_swap(i, j);
                s.do_swap(i, j);
            }
            else if (k == 1)
            {
                ll l = rng.rnd(n), r = rng.rnd(n + 1);
                if (l > r)
                    swap(l, r);
                if (r - l < 2 || r - l > n - 1)
                    continue;
                d = s.d_rev(l, r);
                s.do_rev(l, r);
            }
            else
            {
                ll len = rng.rnd(1, 4), i = rng.rnd(1, n - len), j = rng.rnd(n);
                if (j >= i - 1 && j < i + len)
                    continue;
                d = s.d_move(i, len, j);
                s.do_move(i, len, j);
            }
            s.cur += d;
            double f = s.calc();
            if (abs(f - s.cur) > 1e-6)
            {
                cout << "NG diff " << k << " " << f << " " << s.cur << endl;
                return 1;
            }
            vll q = s.p;
            sort(all(q));
            rep(i, n) if (q[i] != i)
            {
                cout << "NG perm" << endl;
                return 1;
            }
        }
    }
    ll n = 100;
    vector<double> X(n), Y(n);
    rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
    double ini = Tour(X, Y).cur;
    vvll prs = {{10, 60, 30}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (vll pr : prs)
    {
        Tour s = sa_perm(X, Y, timer.ms() + 250, 100, 1, pr);
        vll q = s.p;
        sort(all(q));
        rep(i, n) if (q[i] != i)
        {
            cout << "NG perm2" << endl;
            return 1;
        }
        if (abs(s.cur - s.calc()) > 1e-6 || s.cur > ini * 0.6)
        {
            cout << "NG sa " << pr[0] << pr[1] << pr[2] << " " << s.cur << " " << ini << endl;
            return 1;
        }
    }
    cout << "ok nb_perm" << lf;
}
