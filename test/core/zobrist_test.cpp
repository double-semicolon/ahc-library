#include "core/zobrist.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 300)
    {
        ll n = rng.rnd(1, 30), k = rng.rnd(1, 6);
        Zobrist zb(n, k);
        if ((ll)zb.t.size() != n * k) fail("size");
        vector<int> a(n);
        rep(i, n) a[i] = rng.rnd(k);
        ull h = zb.calc(a);
        map<vector<int>, ull> seen;
        map<ull, vector<int>> inv;
        rep(q, 300)
        {
            ll p = rng.rnd(n), v = rng.rnd(k);
            h ^= zb(p, a[p]) ^ zb(p, v);
            a[p] = v;
            if (h != zb.calc(a)) fail("diff");
            if (seen.count(a) && seen[a] != h) fail("same state, different hash");
            seen[a] = h;
            if (inv.count(h) && inv[h] != a) fail("collision");
            inv[h] = a;
        }
    }
    {
        Zobrist zb(200000, 5);
        vector<ull> s = zb.t;
        sort(s.begin(), s.end());
        if (unique(s.begin(), s.end()) != s.end()) fail("dup key");
        ll bits = 0;
        for (ull x : zb.t) bits += popcount(x);
        double r = (double)bits / (64.0 * zb.t.size());
        if (r < 0.49 || r > 0.51) fail("bit bias");
        set<ull> pr;
        rep(i, 2000) rep(j, i)
        {
            if (!pr.insert(zb.t[i] ^ zb.t[j]).second) fail("pair xor collision");
        }
    }
    {
        Zobrist z1(10), z2;
        z2.init(10);
        if (z1(3) == z2(3)) fail("tables should differ");
        vector<ll> b(10, 0);
        ull h = 0;
        rep(i, 10) h ^= z1(i);
        if (h != z1.calc(b)) fail("k=1 calc");
    }
    {
        ll n = 8;
        Zobrist zb(n, n);
        vector<ll> pm(n);
        iota(pm.begin(), pm.end(), 0);
        map<ull, vector<ll>> inv;
        do
        {
            ull h = zb.calc(pm);
            if (inv.count(h)) fail("perm collision");
            inv[h] = pm;
        } while (next_permutation(pm.begin(), pm.end()));
        if (inv.size() != 40320) fail("perm count");
    }
    cout << "ok" << endl;
}
