#include "base.h"
#include "pattern/graph_tree_0.inc"
#include "pattern/graph_tree_1.inc"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

bool joined(ll n, const vector<array<ll, 3>> &es, ll mask, const vector<char> &need)
{
    vll id(n);
    iota(id.begin(), id.end(), 0);
    rep(e, (ll)es.size())
    {
        if (!(mask >> e & 1)) continue;
        ll x = id[es[e][0]], y = id[es[e][1]];
        if (x == y) continue;
        rep(i, n) if (id[i] == y) id[i] = x;
    }
    ll r = -1;
    rep(v, n)
    {
        if (!need[v]) continue;
        if (r < 0) r = id[v];
        if (id[v] != r) return false;
    }
    return true;
}

int main()
{
    rep(it, 400)
    {
        ll n = rng.rnd(1, 7), m = rng.rnd(0, 9);
        vector<array<ll, 3>> es(m);
        for (auto &e : es) e = {rng.rnd(n), rng.rnd(n), rng.rnd(0, 9)};
        vector<char> on(n);
        for (char &x : on) x = rng.rnd(3) > 0;
        vll ts;
        rep(v, n) if (on[v]) ts.push_back(v);
        ll ba = -1, bb = -1;
        rep(mask, 1LL << m)
        {
            ll w = 0;
            bool in = true;
            rep(e, m)
            {
                if (!(mask >> e & 1)) continue;
                w += es[e][2];
                if (!on[es[e][0]] || !on[es[e][1]]) in = false;
            }
            if (!joined(n, es, mask, on)) continue;
            if (bb < 0 || w < bb) bb = w;
            if (in && (ba < 0 || w < ba)) ba = w;
        }
        SubMst t(n, es);
        rep(round, 2)
        {
            ll w = t.run(on);
            if (w != ba) fail("mst weight");
            if (w >= 0)
            {
                ll mask = 0, s = 0;
                for (ll e : t.use) mask |= 1LL << e, s += es[e][2];
                if (s != w) fail("mst sum");
                if (!joined(n, es, mask, on)) fail("mst joined");
                if (!ts.empty() && (ll)t.use.size() != (ll)ts.size() - 1) fail("mst count");
            }
        }
        vll use;
        ll w = steiner(n, es, ts, use);
        if ((w < 0) != (bb < 0)) fail("steiner reach");
        if (w >= 0)
        {
            ll mask = 0, s = 0;
            set<ll> vs;
            for (ll e : use)
            {
                if (mask >> e & 1) fail("steiner dup");
                mask |= 1LL << e, s += es[e][2];
                vs.insert(es[e][0]);
                vs.insert(es[e][1]);
            }
            if (s != w) fail("steiner sum");
            if (!joined(n, es, mask, on)) fail("steiner joined");
            if (!use.empty() && use.size() + 1 != vs.size()) fail("steiner tree");
            if (w < bb || w > 2 * bb) fail("steiner bound");
        }
    }
    cout << "ok" << endl;
}
