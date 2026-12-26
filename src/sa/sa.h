// 焼きなましの時間・温度・採用判定（exp を呼ばない）をまとめた部品
#pragma once
#include "../base.h"

struct Sa
{
    static constexpr int LN = 1 << 16;
    static inline vector<double> lg;
    double st, tl, t0, t1, T, p = 0;
    ll it = 0, lim = 0;
    int skip = 255;
    bool lin = false;
    Sa(double tl_, double t0_, double t1_) : st(timer.ms()), tl(tl_), t0(t0_), t1(t1_), T(t0_)
    {
        if (lg.empty())
        {
            lg.resize(LN);
            rep(i, LN) lg[i] = log((i + 0.5) / LN);
            for (int i = LN - 1; i > 0; i--) swap(lg[i], lg[rng.rnd(i + 1)]);
        }
    }
    bool next()
    {
        if ((it & skip) == 0)
        {
            if (lim)
            {
                if (it >= lim) return false;
                p = (double)it / lim;
            }
            else
            {
                double now = timer.ms();
                if (now >= tl) return false;
                p = (now - st) / (tl - st);
            }
            T = lin ? t0 + (t1 - t0) * p : t0 * pow(t1 / t0, p);
        }
        it++;
        return true;
    }
    double th() const { return T * lg[it & (LN - 1)]; }
    bool ok(double d) const { return d >= th(); }
};
