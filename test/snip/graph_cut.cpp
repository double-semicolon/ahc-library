#include "base.h"
#include "pattern/graph_cut_0.inc"
#include "pattern/graph_cut_1.inc"
#include "pattern/graph_cut_2.inc"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ll naive_comp(ll n, const vector<pll> &es, const vector<char> &on, const vector<char> &onv, ll bane, ll banv)
{
    vll id(n);
    iota(id.begin(), id.end(), 0);
    rep(e, (ll)es.size())
    {
        auto [a, b] = es[e];
        if (!on[e] || e == bane || !onv[a] || !onv[b] || a == banv || b == banv) continue;
        ll x = id[a], y = id[b];
        if (x == y) continue;
        rep(i, n) if (id[i] == y) id[i] = x;
    }
    set<ll> s;
    rep(i, n) if (onv[i] && i != banv) s.insert(id[i]);
    return s.size();
}

int main()
{
    rep(it, 3000)
    {
        ll n = rng.rnd(1, 12), m = rng.rnd(0, 22);
        vector<pll> es(m);
        for (auto &[a, b] : es) a = rng.rnd(n), b = rng.rnd(n);
        vector<char> on(m), onv(n, 1);
        for (char &x : on) x = rng.rnd(5) > 0;
        bool usev = it % 2;
        if (usev) for (char &x : onv) x = rng.rnd(4) > 0;
        GraphCut gc(n, es);
        ReachCheck rc(n);
        rep(round, 2)
        {
            if (usev)
                gc.build(on, onv);
            else
                gc.build(on);
            ll base = naive_comp(n, es, on, onv, -1, -1);
            if (gc.comp != base) fail("comp");
            rep(e, m)
            {
                bool live = on[e] && onv[es[e].first] && onv[es[e].second];
                bool want = live && naive_comp(n, es, on, onv, e, -1) > base;
                if ((bool)gc.br[e] != want) fail("bridge");
                if (!usev)
                {
                    if (count_comp(n, es, on, e) != naive_comp(n, es, on, onv, e, -1)) fail("count_comp");
                    if (on[e] && rc.reach(gc.g, on, es[e].first, es[e].second, e) == want) fail("reach");
                }
            }
            if (!usev && count_comp(n, es, on, -1) != base) fail("count_comp base");
            rep(v, n)
            {
                bool want = onv[v] && naive_comp(n, es, on, onv, -1, v) > base;
                if ((bool)gc.art[v] != want) fail("art");
            }
            if (m) on[rng.rnd(m)] ^= 1;
        }
    }
    cout << "ok" << endl;
}
