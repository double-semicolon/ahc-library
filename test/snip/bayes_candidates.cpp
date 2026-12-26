#include "base.h"
#include "pattern/bayes_candidates_0.inc"

template <class F> ll plain(ll m, ll q, F ask)
{
    ll lo = 0, hi = m;
    ll per = max(1LL, q / 10);
    while (hi - lo > 1)
    {
        ll md = (lo + hi) / 2, c = 0;
        rep(k, per) c += ask(md);
        bool lt = c * 2 > per || (c * 2 == per && rng.rnd(2));
        if (lt)
            hi = md;
        else
            lo = md;
    }
    return lo;
}

int main(int argc, char **argv)
{
    ll t = argc > 1 ? atoll(argv[1]) : 150;
    ll m = 1000;
    {
        Bayes bz(3);
        bz.upd([&](ll c) { return log(c + 1.0); });
        vector<double> pr = bz.prob();
        rep(c, 3) assert(abs(pr[c] - (c + 1) / 6.0) < 1e-12);
        bz.upd([&](ll c) { return c == 1 ? -2000.0 : -5000.0; });
        pr = bz.prob();
        assert(abs(pr[1] - 1) < 1e-12 && bz.best() == 1);
    }
    for (double p : {0.1, 0.2, 0.3})
        for (ll q : {10, 20, 40, 80})
        {
            ll hb = 0, hp = 0, h1 = 0;
            rep(it, t)
            {
                ll tr = rng.rnd(m), used = 0;
                auto ask = [&](ll x)
                {
                    assert(1 <= x && x <= m - 1);
                    used++;
                    ll r = tr < x;
                    if (rng.rnd01() < p) r ^= 1;
                    return r;
                };
                hb += find_hidden(m, q, p, ask) == tr;
                assert(used == q);
                used = 0;
                hp += plain(m, q, ask) == tr;
                assert(used <= q);
                h1 += plain(m, 10, ask) == tr;
            }
            if (argc > 1) cout << "p=" << p << " q=" << q << " bayes " << 100.0 * hb / t << "% majority " << 100.0 * hp / t << "% once " << 100.0 * h1 / t << "%" << lf;
            if (q == 40 && p < 0.25) assert(hb > hp && hb * 2 > t);
            if (q == 80 && p < 0.15) assert(hb * 10 >= t * 9);
        }
    if (argc > 1)
    {
        double t0 = timer.ms();
        ll tr = 123, s = 0;
        rep(it, 20) s += find_hidden(100000, 50, 0.2, [&](ll x) { return (ll)((tr < x) ^ (rng.rnd01() < 0.2)); });
        cout << "m=1e5 q=50 one run ms " << (timer.ms() - t0) / 20 << " " << s << lf;
    }
    cout << "ok" << lf;
}
