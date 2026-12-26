#include "prob/normal.h"

double integ(double a, double b)
{
    ll k = 20000;
    double h = (b - a) / k, s = npdf(a) + npdf(b);
    rep(i, 1, k) s += npdf(a + h * i) * (i % 2 ? 4 : 2);
    return s * h / 3;
}

double snip(ll y)
{
    double m = 3.2, s = 1.5;
#include "src/prob/normal_0.inc"
    assert(abs(pb - ncdf((60.0 - 50) / 10)) < 1e-12);
    assert(abs(z - 1.959964) < 1e-5);
    assert(abs(lp - log(npdf(x, 50, 10))) < 1e-9);
    assert(x > -100 && x < 200);
    return lobs(y, m, s);
}

int main(int argc, char **argv)
{
    {
        ll k = 400000;
        double s = 0, s2 = 0, c1 = 0;
        rep(i, k)
        {
            double x = nrand();
            s += x, s2 += x * x, c1 += x < 1;
        }
        assert(abs(s / k) < 0.01);
        assert(abs(s2 / k - 1) < 0.02);
        assert(abs(c1 / k - ncdf(1)) < 0.005);
        Rng r2;
        r2.seed(12345);
        s = 0, s2 = 0;
        rep(i, k)
        {
            double x = nrand(7, 3, r2);
            s += x, s2 += (x - 7) * (x - 7);
        }
        assert(abs(s / k - 7) < 0.03);
        assert(abs(s2 / k - 9) < 0.15);
    }
    for (double x = -6; x <= 6; x += 0.37)
    {
        assert(abs(ncdf(x) - integ(-12, x)) < 1e-9);
        assert(abs(nlpdf(x) - log(npdf(x))) < 1e-9);
        assert(abs(nlcdf(x) - log(ncdf(x))) < 1e-9);
        assert(abs(ncdf(x * 2 + 1, 1, 2) - ncdf(x)) < 1e-12);
        assert(abs(npdf(x * 2 + 1, 1, 2) - npdf(x) / 2) < 1e-12);
        assert(abs(nlpdf(x * 2 + 1, 1, 2) - log(npdf(x) / 2)) < 1e-9);
        assert(abs(nlcdf(x * 2 + 1, 1, 2) - nlcdf(x)) < 1e-12);
        for (double y = x; y <= 6; y += 0.71)
        {
            assert(abs(nprob(x, y) - integ(x, y)) < 1e-9);
            assert(abs(nprob(x * 3 - 2, y * 3 - 2, -2, 3) - nprob(x, y)) < 1e-12);
        }
    }
    assert(nprob(2, 1) == 0);
    for (double x = -100; x <= 9; x += 0.173)
    {
        long double ex = logl(0.5L * erfcl(-(long double)x / sqrtl(2.0L)));
        if (x < -30)
            assert(abs(nlcdf(x) - (double)ex) < 1e-4);
        else
            assert(abs(nlcdf(x) - (double)ex) < 1e-9 * max(1.0, abs((double)ex)));
    }
    assert(nlcdf(8) < 0 && nlcdf(8) > -1e-14);
    {
        double p = nprob(8, 9), q = (double)(0.5L * erfcl(8 / sqrtl(2.0L)) - 0.5L * erfcl(9 / sqrtl(2.0L)));
        assert(p > 0 && abs(p / q - 1) < 1e-9);
        assert(abs(nlprob(8, 9) - log(q)) < 1e-9);
        assert(nlprob(50, 51) == log(1e-300));
        assert(abs(nlprob(8, 9, 0, 1) - nlprob(18, 20, 2, 2)) < 1e-9);
    }
    for (double p = 0.0005; p < 1; p += 0.0137)
    {
        double x = ninv(p);
        assert(abs(ncdf(x) - p) < 1e-12);
    }
    assert(abs(ninv(0.5)) < 1e-9);
    {
        double m = 3.2, s = 1.5, tot = 0;
        rep(y, 0, 40) tot += exp(snip(y));
        assert(abs(tot - 1) < 1e-9);
        assert(abs(exp(snip(0)) - ncdf(0.5, m, s)) < 1e-12);
        assert(abs(exp(snip(-3)) - ncdf(0.5, m, s)) < 1e-12);
    }
    if (argc > 1)
    {
        ll k = 10000000;
        double t0 = timer.ms(), s = 0;
        rep(i, k) s += nrand();
        double t1 = timer.ms();
        rep(i, k) s += ncdf(i * 1e-6 - 5);
        double t2 = timer.ms();
        rep(i, k) s += nlpdf(i * 1e-6 - 5, 1, 2);
        double t3 = timer.ms();
        rep(i, k / 100) s += ninv((i + 0.5) / (k / 100));
        double t4 = timer.ms();
        rep(i, k) s += nlcdf(i * 1e-6 - 5);
        double t5 = timer.ms();
        cout << "nrand ns " << (t1 - t0) * 1e6 / k << " ncdf ns " << (t2 - t1) * 1e6 / k << " nlpdf ns " << (t3 - t2) * 1e6 / k << " ninv ns " << (t4 - t3) * 1e6 / (k / 100) << " nlcdf ns " << (t5 - t4) * 1e6 / k << " " << s << lf;
    }
    cout << "ok" << lf;
}
