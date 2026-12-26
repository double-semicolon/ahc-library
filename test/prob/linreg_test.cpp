#include "prob/linreg.h"
#include "prob/normal.h"

vector<long double> gauss(vector<vector<long double>> m, vector<long double> v)
{
    ll n = v.size();
    rep(c, n)
    {
        ll p = c;
        rep(r, c, n) if (fabsl(m[r][c]) > fabsl(m[p][c])) p = r;
        swap(m[c], m[p]);
        swap(v[c], v[p]);
        rep(r, n) if (r != c)
        {
            long double f = m[r][c] / m[c][c];
            rep(k, n) m[r][k] -= f * m[c][k];
            v[r] -= f * v[c];
        }
    }
    rep(c, n) v[c] /= m[c][c];
    return v;
}

struct Res
{
    double e0, e1, e2;
};

Res trial(ll n, ll m, double sd, double pm, double ps)
{
    vector<double> tr(n);
    rep(i, n) tr[i] = nrand(pm, ps);
    vvll ids(m);
    vector<double> y(m);
    rep(k, m)
    {
        rep(i, n) if (rng.rnd(2)) ids[k].pub(i);
        if (ids[k].empty()) ids[k].pub(rng.rnd(n));
        double s = 0;
        for (ll i : ids[k]) s += tr[i];
        y[k] = nrand(s, sd);
    }
#include "src/prob/linreg_0.inc"
    assert((ll)w.size() == n && (ll)v.size() == n);
    vector<double> w0 = lr.solve(1e-6);
    Res r{0, 0, 0};
    rep(i, n) r.e0 += abs(w0[i] - tr[i]) / n, r.e1 += abs(w[i] - tr[i]) / n, r.e2 += sqrt(v[i]) * sd / n;
    return r;
}

int main(int argc, char **argv)
{
    rep(it, 300)
    {
        ll n = rng.rnd(1, 9), m = rng.rnd(0, 20);
        double lam = it % 3 == 0 ? 0.5 : rng.rnd01() * 3 + 0.01;
        vector<double> pr(n);
        rep(i, n) pr[i] = rng.rnd01() * 10 - 5;
        LinReg a(n), b(n), c(n);
        vector<vector<long double>> mt(n, vector<long double>(n, 0));
        vector<long double> rh(n, 0);
        bool bin = it % 2;
        rep(k, m)
        {
            vector<double> x(n, 0.0);
            vector<pair<ll, double>> sp;
            vll ids;
            rep(i, n) if (rng.rnd(3))
            {
                x[i] = bin ? 1.0 : rng.rnd01() * 4 - 2;
                sp.pub({i, x[i]});
                ids.pub(i);
            }
            double y = rng.rnd01() * 20 - 10, wt = rng.rnd01() * 2 + 0.1;
            a.add(x, y, wt);
            b.add_sp(sp, y, wt);
            if (bin) c.add_ids(ids, y, wt);
            rep(i, n) rep(j, n) mt[i][j] += (long double)wt * x[i] * x[j];
            rep(i, n) rh[i] += (long double)wt * x[i] * y;
        }
        rep(i, n) mt[i][i] += lam, rh[i] += lam * pr[i];
        vector<long double> ex = gauss(mt, rh);
        vector<double> ga = a.solve(lam, pr), gb = b.solve(lam, pr);
        rep(i, n) assert(abs(ga[i] - (double)ex[i]) < 1e-7 && abs(gb[i] - (double)ex[i]) < 1e-7);
        if (bin)
        {
            vector<double> gc = c.solve(lam, pr);
            rep(i, n) assert(abs(gc[i] - (double)ex[i]) < 1e-7);
        }
        rep(i, n) rh[i] -= lam * pr[i];
        ex = gauss(mt, rh);
        ga = a.solve(lam);
        rep(i, n) assert(abs(ga[i] - (double)ex[i]) < 1e-7);
        vector<vector<double>> iv = a.inv(lam);
        vector<double> vr = a.var(lam);
        rep(i, n)
        {
            rep(j, n)
            {
                long double s = 0;
                rep(k, n) s += mt[i][k] * iv[k][j];
                assert(fabsl(s - (i == j)) < 1e-7);
            }
            assert(vr[i] == iv[i][i] && vr[i] > 0);
        }
    }
    rep(it, 50)
    {
        ll n = rng.rnd(1, 12);
        vector<double> tr(n);
        rep(i, n) tr[i] = rng.rnd01() * 100;
        LinReg a(n);
        rep(k, n * 3)
        {
            vector<double> x(n);
            double y = 0;
            rep(i, n) x[i] = rng.rnd01() * 2 - 1, y += x[i] * tr[i];
            a.add(x, y);
        }
        vector<double> g = a.solve(1e-9);
        rep(i, n) assert(abs(g[i] - tr[i]) < 1e-4);
    }
    {
        Res s{0, 0, 0};
        rep(it, 20)
        {
            Res r = trial(20, 60, 10, 50, 20);
            s.e0 += r.e0 / 20, s.e1 += r.e1 / 20, s.e2 += r.e2 / 20;
        }
        assert(s.e1 < s.e0 && s.e1 < 8);
    }
    if (argc > 1)
    {
        for (ll m : {15, 30, 60, 120, 240})
        {
            Res s{0, 0, 0};
            ll t = 300;
            rep(it, t)
            {
                Res r = trial(30, m, 10, 50, 20);
                s.e0 += r.e0 / t, s.e1 += r.e1 / t, s.e2 += r.e2 / t;
            }
            cout << "n=30 m=" << m << " lam~0 err " << s.e0 << " ridge err " << s.e1 << " mean post sd " << s.e2 << lf;
        }
        for (ll n : {50, 100, 200, 400})
        {
            LinReg a(n);
            double t0 = timer.ms();
            rep(k, 2 * n)
            {
                vll ids;
                rep(i, n) if (rng.rnd(2)) ids.pub(i);
                a.add_ids(ids, rng.rnd01());
            }
            double t1 = timer.ms();
            vector<double> g = a.solve(1.0);
            double t2 = timer.ms();
            vector<double> vr = a.var(1.0);
            double t3 = timer.ms();
            cout << "n=" << n << " add_ids x" << 2 * n << " " << t1 - t0 << " ms, solve " << t2 - t1 << " ms, var " << t3 - t2 << " ms " << g[0] + vr[0] << lf;
        }
    }
    cout << "ok" << lf;
}
