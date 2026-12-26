#include "base.h"
#include "pattern/query_design_0.inc"

int main(int argc, char **argv)
{
    ll t = argc > 1 ? atoll(argv[1]) : 5;
    {
        vll cand = {0, 1, 2, 3, 4, 5, 6, 7};
        vector<double> pr(8, 0.125);
        vll qs = {1, 2, 4, 7};
        ll q = pick_query(cand, pr, qs, 2, [&](ll c, ll x) { return (ll)(c < x); });
        assert(q == 4);
        pr = {0.5, 0.3, 0.1, 0.1, 0, 0, 0, 0};
        q = pick_query(cand, pr, qs, 2, [&](ll c, ll x) { return (ll)(c < x); });
        assert(q == 1);
        assert(abs(entropy({0.5, 0.25, 0.25}) - 1.5) < 1e-12);
        assert(entropy({1.0, 0.0}) == 0);
    }
    ll len = 4, kv = 6;
    for (ll mode : {0, 1, 2})
    {
        double tot = 0;
        ll mx = 0;
        rep(it, t)
        {
            ll tr = rng.rnd(1296), used = 0;
            auto ask = [&](ll q)
            {
                used++;
                ll h = 0, c = tr;
                rep(i, len) h += c % kv == q % kv, c /= kv, q /= kv;
                return h;
            };
            ll g = guess_code(len, kv, mode, ask);
            assert(g == tr && used <= 12);
            tot += used;
            chmax(mx, used);
        }
        if (argc > 1) cout << "mode " << mode << " avg queries " << tot / t << " max " << mx << lf;
    }
    cout << "ok" << lf;
}
