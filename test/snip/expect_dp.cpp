#include "base.h"
#include "pattern/expect_dp_0.inc"


double sim(const string& s, ll n)
{
    double tot = 0;
    rep(k, n)
    {
        ll i = si, j = sj;
        rep(t, s.size())
        {
            if (rng.rnd01() < p) continue;
            ll ni = i + (s[t] == 'D') - (s[t] == 'U');
            ll nj = j + (s[t] == 'R') - (s[t] == 'L');
            if (ni < 0 || ni >= H || nj < 0 || nj >= W || g[ni][nj] == '#') continue;
            i = ni, j = nj;
            if (i == gi && j == gj)
            {
                tot += M - t;
                break;
            }
        }
    }
    return tot / n;
}

int main()
{
    H = 1, W = 4, g = {"...."}, si = 0, sj = 0, gi = 0, gj = 3, M = 10, p = 0;
    assert(abs(expv("RRR") - 8) < 1e-9);
    assert(abs(expv("RR") - 0) < 1e-9);
    assert(abs(expv("LRRRR") - 7) < 1e-9);
    p = 0.5;
    assert(abs(expv("RRR") - 8 * 0.125) < 1e-9);
    assert(abs(expv("RRRR") - (8 * 0.125 + 7 * 3 * 0.0625)) < 1e-9);

    H = 5, W = 6, M = 40;
    g = {"......", ".##...", "...#..", ".#....", "......"};
    si = 0, sj = 0, gi = 4, gj = 5;
    string c = "UDLR";
    rep(k, 6)
    {
        p = 0.1 + 0.1 * k;
        string s = "DDRRDDRRR";
        rep(q, 20) s += c[rng.rnd(4)];
        rep(q, 8) s += "DR"[rng.rnd(2)];
        double e = expv(s), m = sim(s, 200000);
        assert(e > 0);
        assert(abs(e - m) < 0.5);
    }
    cout << "ok" << lf;
}
