#include "core/zobrist.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

bool t0(ll n, ll k, vector<int> a, ll p, ll v)
{
    vector<int> want = a;
    want[p] = v;
#include "src/core/zobrist_0.inc"
    return a == want && h == zb.calc(a);
}

bool t1(ll n, vll perm, ll i, ll j)
{
    vll want = perm;
    swap(want[i], want[j]);
#include "src/core/zobrist_1.inc"
    return perm == want && h == zb.calc(perm);
}

bool t2(ll n, ll m, vector<char> in, ll pos, ll npos, ll x)
{
    vector<char> w = in;
    w[x] = !w[x];
#include "src/core/zobrist_2.inc"
    ull g = zp(npos);
    rep(i, n) if (w[i]) g ^= zs(i);
    ull g2 = zp(npos, 0);
    rep(i, n) if (in[i]) g2 ^= zs(i, 0);
    return pos == npos && h == g && g == g2;
}

bool t3(ll k, vll b, ll bi, ll v)
{
    ll m = b.size(), u = b[bi];
#include "src/core/zobrist_3.inc"
    b[bi] = v;
    shuffle(b.begin(), b.end(), mt19937(k * 7 + m));
    ull g = 0;
    rep(i, m) g += zc(b[i]);
    return h == g;
}

#include "src/core/zobrist_4.inc"

void t4()
{
    ll n = rng.rnd(1, 20), k = rng.rnd(1, 5);
    zb.init(n, k);
    vector<int> a(n);
    rep(i, n) a[i] = rng.rnd(k);
    Board x, y;
    x.load(a);
    y.load(a);
    if (x.h != zb.calc(a)) fail("4 load");
    rep(q, 30)
    {
        ll p = rng.rnd(n), v = rng.rnd(k);
        x.put(p, v);
        a[p] = v;
        if (x.a != a || x.h != zb.calc(a)) fail("4 put");
        Board z = x;
        if (z.h != x.h) fail("4 copy");
        if ((x.h == y.h) != (x.a == y.a)) fail("4 equal");
    }
}

int main()
{
    rep(it, 300) t4();
    rep(it, 3000)
    {
        ll n = rng.rnd(1, 20), k = rng.rnd(1, 5);
        vector<int> a(n);
        rep(i, n) a[i] = rng.rnd(k);
        if (!t0(n, k, a, rng.rnd(n), rng.rnd(k))) fail("0");
        vll pm(n);
        iota(pm.begin(), pm.end(), 0);
        rep(i, n) swap(pm[i], pm[rng.rnd(i, n)]);
        if (!t1(n, pm, rng.rnd(n), rng.rnd(n))) fail("1");
        ll m = rng.rnd(1, 10);
        vector<char> in(n);
        rep(i, n) in[i] = rng.rnd(2);
        if (!t2(n, m, in, rng.rnd(m), rng.rnd(m), rng.rnd(n))) fail("2");
        vll b(rng.rnd(1, 12));
        for (ll &x : b) x = rng.rnd(k);
        if (!t3(k, b, rng.rnd(b.size()), rng.rnd(k))) fail("3");
    }
    {
        Zobrist zx(3);
        ull h = 0;
        h ^= zx(1);
        h ^= zx(1);
        if (h != 0) fail("xor cancels");
        ull g = 0;
        g += zx(1);
        g += zx(1);
        if (g == 0) fail("sum keeps");
    }
    cout << "ok" << endl;
}
