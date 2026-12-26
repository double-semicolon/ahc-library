// 正規分布：乱数、確率密度、累積分布、区間に入る確率、それぞれの対数、逆関数
#pragma once
#include "../base.h"

inline double nrand(Rng &r = rng)
{
    while (true)
    {
        double u = r.rnd01() * 2 - 1, v = r.rnd01() * 2 - 1, s = u * u + v * v;
        if (s > 0 && s < 1) return u * sqrt(-2.0 * log(s) / s);
    }
}
inline double nrand(double m, double s, Rng &r = rng) { return m + s * nrand(r); }

inline double npdf(double x) { return exp(-0.5 * x * x) * 0.3989422804014327; }
inline double npdf(double x, double m, double s) { return npdf((x - m) / s) / s; }
inline double nlpdf(double x) { return -0.5 * x * x - 0.9189385332046727; }
inline double nlpdf(double x, double m, double s) { return nlpdf((x - m) / s) - log(s); }

inline double ncdf(double x) { return 0.5 * erfc(-x * 0.7071067811865476); }
inline double ncdf(double x, double m, double s) { return ncdf((x - m) / s); }
inline double nlcdf(double x)
{
    if (x > 0) return log1p(-ncdf(-x));
    if (x > -30) return log(ncdf(x));
    double t = 1.0 / (x * x);
    return nlpdf(x) - log(-x) + log1p(-t + 3 * t * t);
}
inline double nlcdf(double x, double m, double s) { return nlcdf((x - m) / s); }

inline double nprob(double a, double b)
{
    if (a >= b) return 0;
    if (a > 0) return ncdf(-a) - ncdf(-b);
    return ncdf(b) - ncdf(a);
}
inline double nprob(double a, double b, double m, double s) { return nprob((a - m) / s, (b - m) / s); }
inline double nlprob(double a, double b) { return log(max(nprob(a, b), 1e-300)); }
inline double nlprob(double a, double b, double m, double s) { return nlprob((a - m) / s, (b - m) / s); }

inline double ninv(double p)
{
    assert(0 < p && p < 1);
    double lo = -40, hi = 40;
    rep(i, 80)
    {
        double md = (lo + hi) / 2;
        if (ncdf(md) < p)
            lo = md;
        else
            hi = md;
    }
    return (lo + hi) / 2;
}
