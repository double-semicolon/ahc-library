#include "base.h"
#include "pattern/multi_start_0.inc"
#include "pattern/multi_start_1.inc"
#include "pattern/multi_start_2.inc"
#include "pattern/multi_start_3.inc"

bool valid(const Sol& s)
{
    if ((ll)s.p.size() != n) return false;
    vll c(n, 0);
    for (ll v : s.p)
    {
        if (v < 0 || v >= n) return false;
        c[v]++;
    }
    rep(i, n) if (c[i] != 1) return false;
    return abs(calc(s.p) - s.sc) < 1e-6;
}

int main()
{
    n = 40;
    px.resize(n);
    py.resize(n);
    rep(i, n)
    {
        px[i] = rng.rnd(0, 1000);
        py[i] = rng.rnd(0, 1000);
    }
    double rnd_sc = 0;
    rep(i, 20) rnd_sc += init_sol().sc / 20;

    double t = timer.ms();
    Sol a = multi_start(4, t + 400, 30, 0.3);
    double e = timer.ms() - t;
    assert(valid(a));
    assert(a.sc < rnd_sc * 0.6);
    assert(e > 350 && e < 5000);

    t = timer.ms();
    Sol b = multi_start(4, t + 400, 1e-9, 1e-9);
    assert(valid(b));
    assert(b.sc < rnd_sc * 0.6);

    t = timer.ms();
    Sol c = multi_qual(4, 0.4, t + 400, 30, 0.3, 3);
    e = timer.ms() - t;
    assert(valid(c));
    assert(c.sc < rnd_sc * 0.6);
    assert(e > 350 && e < 5000);

    t = timer.ms();
    Sol d = multi_start(1, t + 100, 30, 0.3);
    assert(valid(d));

    t = timer.ms();
    Sol h = multi_hc(t + 400, 3000);
    e = timer.ms() - t;
    assert(valid(h));
    assert(h.sc < rnd_sc * 0.6);
    assert(h.sc <= b.sc * 1.2);
    assert(e > 350 && e < 5000);

    t = timer.ms();
    spread(4, 50, 30, 0.3);
    e = timer.ms() - t;
    assert(e > 180 && e < 5000);

    t = timer.ms();
    Sol f = init_sol();
    run_once(f, t, t - 10, 30, 0.3);
    assert(valid(f));
    assert(valid(multi_start(3, t - 5, 30, 0.3)));
    assert(valid(multi_qual(3, 0.4, t - 5, 30, 0.3, 3)));
    assert(valid(multi_hc(t - 5, 3000)));
    assert(timer.ms() - t < 1000);

    cout << "ok" << lf;
    return 0;
}
