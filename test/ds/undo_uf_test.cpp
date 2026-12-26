#include "ds/undo_uf.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

struct Naive
{
    ll n;
    vector<ll> id;
    Naive(ll n_, const vector<pll> &es) : n(n_), id(n_)
    {
        iota(id.begin(), id.end(), 0);
        for (auto [a, b] : es)
        {
            ll x = id[a], y = id[b];
            if (x == y) continue;
            rep(i, n) if (id[i] == y) id[i] = x;
        }
    }
    ll count() const
    {
        set<ll> s(id.begin(), id.end());
        return s.size();
    }
    ll size(ll a) const
    {
        ll c = 0;
        rep(i, n) if (id[i] == id[a]) c++;
        return c;
    }
};

int main()
{
    rep(it, 1500)
    {
        ll n = rng.rnd(1, 25);
        UndoUF uf(n);
        if (it % 2)
        {
            uf.init(3);
            uf.merge(0, 1);
            uf.init(n);
        }
        vector<pll> es;
        vector<ll> snaps;
        rep(q, 120)
        {
            ll t = rng.rnd(10);
            if (t < 5)
            {
                ll a = rng.rnd(n), b = rng.rnd(n);
                bool was = Naive(n, es).id[a] != Naive(n, es).id[b];
                if (uf.merge(a, b) != was) fail("merge result");
                es.emplace_back(a, b);
            }
            else if (t < 7)
            {
                if (!es.empty())
                {
                    uf.undo();
                    es.pop_back();
                }
            }
            else if (t == 7)
            {
                snaps.push_back(uf.snapshot());
                if (snaps.back() != (ll)es.size()) fail("snapshot");
            }
            else if (t == 8 && !snaps.empty())
            {
                ll s = snaps[rng.rnd(snaps.size())];
                if (s <= (ll)es.size())
                {
                    uf.rollback(s);
                    es.resize(s);
                }
            }
            Naive nv(n, es);
            if (uf.count() != nv.count()) fail("count");
            rep(c, 5)
            {
                ll a = rng.rnd(n), b = rng.rnd(n);
                if (uf.same(a, b) != (nv.id[a] == nv.id[b])) fail("same");
                if (uf.size(a) != nv.size(a)) fail("size");
                if (uf.leader(a) != uf.leader(uf.leader(a))) fail("leader");
                if (uf.same(a, b) != (uf.leader(a) == uf.leader(b))) fail("leader same");
            }
        }
        uf.rollback(0);
        if (uf.count() != n) fail("rollback 0");
        rep(i, n) if (uf.p[i] != -1) fail("not restored");
    }
    {
        ll n = 1 << 12;
        UndoUF uf(n);
        rep(i, n - 1) uf.merge(i, i + 1);
        ll mx = 0;
        rep(i, n)
        {
            ll d = 0, a = i;
            while (uf.p[a] >= 0) a = uf.p[a], d++;
            chmax(mx, d);
        }
        if (mx > 12) fail("depth");
        UndoUF u2(n);
        for (ll w = 1; w < n; w *= 2)
            for (ll i = 0; i + w < n; i += 2 * w) u2.merge(i, i + w);
        mx = 0;
        rep(i, n)
        {
            ll d = 0, a = i;
            while (u2.p[a] >= 0) a = u2.p[a], d++;
            chmax(mx, d);
        }
        if (mx > 12) fail("depth2");
    }
    cout << "ok" << endl;
}
