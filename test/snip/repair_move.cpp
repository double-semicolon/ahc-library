#include "base.h"
#include "pattern/repair_move_0.inc"
#define CHK(x) if (!(x)) { cout << "NG " << #x << " line " << __LINE__ << endl; return 1; }

ll cnt_bad(const vll &a)
{
    ll b = 0;
    rep(i, n - 1) b += a[i] == a[i + 1];
    return b;
}

ll cnt_sc(const vll &a)
{
    ll s = 0;
    rep(i, n) s += val[i][a[i]];
    return s;
}

ll brute()
{
    ll tot = 1, opt = -1;
    rep(i, n) tot *= m;
    vll a(n);
    rep(x, tot)
    {
        ll y = x;
        rep(i, n) a[i] = y % m, y /= m;
        if (cnt_bad(a) == 0) opt = max(opt, cnt_sc(a));
    }
    return opt;
}

int main()
{
    ll hit = 0, tot = 0, stay = 0;
    rep(t, 14)
    {
        n = rng.rnd(2, 8), m = t < 4 ? 2 : rng.rnd(3, 5);
        if (t < 4) n = 4;
        val.assign(n, vll(m, 0));
        rep(i, n) rep(v, m) val[i][v] = rng.rnd(0, 101);
        ll opt = brute();

        c.assign(n, 0);
        rep(i, n) c[i] = i % 2;
        sc = cnt_sc(c), bad = 0;
        rep(k, 3000)
        {
            put(rng.rnd(n), rng.rnd(m));
            CHK(sc == cnt_sc(c) && bad == cnt_bad(c));
        }

        rep(i, n) c[i] = i % 2;
        ll first = cnt_sc(c);
        K = t < 4 ? n : 4;
        vll r = solve(40, 30, 1);
        CHK(sc == cnt_sc(c) && bad == 0 && cnt_bad(c) == 0);
        CHK((ll)r.size() == n && cnt_bad(r) == 0);
        rep(i, n) CHK(0 <= r[i] && r[i] < m);
        CHK(first <= cnt_sc(r) && cnt_sc(r) <= opt);
        tot++, hit += cnt_sc(r) == opt;

        if (t < 4)
        {
            rep(i, n) c[i] = i % 2;
            K = 1;
            vll q = solve(10, 30, 1);
            CHK(cnt_bad(q) == 0);
            stay += cnt_sc(q) == first;
        }
    }
    CHK(stay == 4);
    CHK(hit == tot);
    cout << "ok snippets repair_move " << hit << "/" << tot << lf;
    return 0;
}
