#include "base.h"
#include "prob/normal.h"
#include "pattern/noise_avg_0.inc"

int main(int argc, char **argv)
{
    ll t = argc > 1 ? atoll(argv[1]) : 3000;
    double sd = 10;
    {
        Avg a;
        assert(a.mean() == 0 && a.sd() == 0);
        for (double x : {1.0, 2.0, 3.0, 6.0}) a.add(x);
        assert(a.k == 4 && abs(a.mean() - 3) < 1e-12);
        assert(abs(a.sd() - sqrt(14.0 / 3)) < 1e-12);
        assert(abs(a.se(10) - 5) < 1e-12);
        assert(abs(a.post(0, 1e9, 10) - 3) < 1e-6);
        assert(abs(a.post(7, 1e-9, 10) - 7) < 1e-6);
        assert(abs(a.post(7, 5, 10) - (7 / 25.0 + 3 * 4 / 100.0) / (1 / 25.0 + 4 / 100.0)) < 1e-12);
        assert(need(10, 5, 2) == 16 && need(10, 100, 2) == 1 && need(10, 3, 1.96) == 43);
    }
    for (ll k : {1, 4, 16, 64})
    {
        double e = 0, ep = 0, es = 0;
        ll okc = 0;
        rep(it, t)
        {
            double tr = nrand(50, 5);
            Avg a, b;
            rep(i, k) a.add(nrand(tr, sd)), b.add(nrand(tr - 5, sd));
            e += abs(a.mean() - tr) / t;
            ep += abs(a.post(50, 5, sd) - tr) / t;
            es += a.sd() / t;
            okc += a.mean() > b.mean();
        }
        double th = sd * sqrt(2 / acos(-1.0)) / sqrt((double)k);
        if (argc > 1) cout << "k=" << k << " mean abs err " << e << " (theory " << th << ") with prior " << ep << " est sd " << es << " cmp d=5 correct " << 100.0 * okc / t << "% (theory " << 100 * ncdf(5 * sqrt((double)k) / (sd * sqrt(2.0))) << "%)" << lf;
        assert(abs(e - th) < th * 0.1);
        assert(ep < e);
        assert(abs(100.0 * okc / t - 100 * ncdf(5 * sqrt((double)k) / (sd * sqrt(2.0)))) < 4);
    }
    for (double z : {1.0, 1.5, 2.0, 2.5})
    {
        ll okc = 0, used = 0;
        vector<double> ds(t);
        rep(it, t)
        {
            double d = rng.rnd01() * 20, va = 50, vb = 50 - d;
            ds[it] = d;
            ll big = cmp_noisy([&](ll i) { used++; return nrand(i == 0 ? va : vb, sd); }, sd, z, 50);
            okc += big == 0;
        }
        double avg = (double)used / t / 2;
        ll kf = max(1LL, llround(avg)), okf = 0;
        rep(it, t)
        {
            Avg a, b;
            rep(i, kf) a.add(nrand(50, sd)), b.add(nrand(50 - ds[it], sd));
            okf += a.mean() > b.mean();
        }
        if (argc > 1) cout << "z=" << z << " seq correct " << 100.0 * okc / t << "% avg k " << avg << " | fixed k=" << kf << " correct " << 100.0 * okf / t << "%" << lf;
        if (z >= 2) assert(okc * 100 > t * 90);
    }
    cout << "ok" << lf;
}
