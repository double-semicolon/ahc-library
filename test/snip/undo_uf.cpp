#include "ds/undo_uf.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

void t0(ll n, ll a, ll b)
{
#include "src/ds/undo_uf_0.inc"
    if (!s) fail("0 same");
    if (c != (a == b ? n : n - 1)) fail("0 count");
    if (z != (a == b ? 1 : 2)) fail("0 size");
    if (uf.count() != n || (a != b && uf.same(a, b))) fail("0 undo");
    if (uf.snapshot() != 0) fail("0 hist");
}

ll t1(UndoUF &uf, const vector<pll> &add)
{
#include "src/ds/undo_uf_1.inc"
    if (uf.snapshot() != t) fail("1 snapshot");
    return c;
}

struct WUF
{
    ll n = 0, comp = 0;
    vector<int> p;
    vector<ll> w;
    vector<pair<int, int>> hist;
    WUF(const vll &w_) : n(w_.size()), comp(w_.size()), p(w_.size(), -1), w(w_) {}
    ll leader(ll a) const
    {
        while (p[a] >= 0) a = p[a];
        return a;
    }
    bool merge(ll a, ll b)
    {
        a = leader(a);
        b = leader(b);
        if (a == b)
        {
            hist.emplace_back(-1, 0);
            return false;
        }
        if (p[a] > p[b]) swap(a, b);
        hist.emplace_back((int)b, p[b]);
        p[a] += p[b];
        w[a] += w[b];
        p[b] = (int)a;
        comp--;
        return true;
    }
    void undo()
    {
        auto [b, pb] = hist.back();
        hist.pop_back();
        if (b < 0) return;
        int a = p[b];
        p[b] = pb;
        p[a] -= pb;
        w[a] -= w[b];
        comp++;
    }
};

int main()
{
    rep(it, 2000)
    {
        ll n = rng.rnd(1, 20);
        t0(n, rng.rnd(n), rng.rnd(n));
        UndoUF uf(n);
        vector<pll> base(rng.rnd(0, n)), add(rng.rnd(0, 6));
        for (auto &[a, b] : base) a = rng.rnd(n), b = rng.rnd(n);
        for (auto &[a, b] : add) a = rng.rnd(n), b = rng.rnd(n);
        for (auto [a, b] : base) uf.merge(a, b);
        vector<int> keep = uf.p;
        ll before = uf.count();
        UndoUF full(n);
        for (auto [a, b] : base) full.merge(a, b);
        for (auto [a, b] : add) full.merge(a, b);
        rep(r, 2)
        {
            if (t1(uf, add) != full.count()) fail("1 count");
            if (uf.p != keep || uf.count() != before) fail("1 restore");
        }
        vll w0(n);
        for (ll &x : w0) x = rng.rnd(-9, 10);
        WUF wu(w0);
        vector<pll> es;
        rep(q, 40)
        {
            if (rng.rnd(3) && true)
            {
                ll a = rng.rnd(n), b = rng.rnd(n);
                wu.merge(a, b);
                es.emplace_back(a, b);
            }
            else if (!es.empty())
            {
                wu.undo();
                es.pop_back();
            }
            UndoUF g(n);
            for (auto [a, b] : es) g.merge(a, b);
            rep(v, n)
            {
                ll tot = 0;
                rep(u, n) if (g.same(u, v)) tot += w0[u];
                if (wu.w[wu.leader(v)] != tot) fail("weight");
            }
        }
    }
    cout << "ok" << endl;
}
