#include "base.h"
#include "pattern/perm_bitdp_0.inc"
#include "pattern/perm_bitdp_1.inc"
#include "pattern/perm_bitdp_2.inc"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ll path_len(const vll &ord, const vvll &d)
{
    ll s = 0;
    rep(i, (ll)ord.size() - 1) s += d[ord[i]][ord[i + 1]];
    return s;
}

int main()
{
    rep(it, 400)
    {
        ll m = rng.rnd(0, 8);
        vvll c(m, vll(m));
        vll sc(m), ec(m);
        rep(i, m) rep(j, m) c[i][j] = rng.rnd(0, 50);
        bool zero = it % 3 == 0;
        rep(i, m) sc[i] = zero ? 0 : rng.rnd(0, 50), ec[i] = zero ? 0 : rng.rnd(0, 50);
        auto [best, ord] = perm_dp(c, sc, ec);
        vll p(m);
        iota(p.begin(), p.end(), 0);
        ll want = m ? INF : 0;
        if (m) do
            {
                ll s = sc[p[0]] + ec[p[m - 1]];
                rep(i, m - 1) s += c[p[i]][p[i + 1]];
                chmin(want, s);
            } while (next_permutation(p.begin(), p.end()));
        if (best != want) fail("perm_dp value");
        if ((ll)ord.size() != m) fail("perm_dp size");
        vll q = ord;
        sort(q.begin(), q.end());
        rep(i, m) if (q[i] != i) fail("perm_dp perm");
        if (m)
        {
            ll s = sc[ord[0]] + ec[ord[m - 1]];
            rep(i, m - 1) s += c[ord[i]][ord[i + 1]];
            if (s != best) fail("perm_dp restore");
        }
    }
    rep(it, 300)
    {
        ll m = rng.rnd(1, 9);
        vll t(m), w(m);
        rep(i, m) t[i] = rng.rnd(1, 10), w[i] = rng.rnd(0, 10);
        auto [best, ord] = order_dp(t, w);
        vll p(m);
        iota(p.begin(), p.end(), 0);
        ll want = INF;
        do
        {
            ll s = 0, now = 0;
            rep(i, m)
            {
                now += t[p[i]];
                s += w[p[i]] * now;
            }
            chmin(want, s);
        } while (next_permutation(p.begin(), p.end()));
        if (best != want) fail("order_dp value");
        ll s = 0, now = 0;
        if ((ll)ord.size() != m) fail("order_dp size");
        rep(i, m)
        {
            now += t[ord[i]];
            s += w[ord[i]] * now;
        }
        if (s != best) fail("order_dp restore");
    }
    rep(it, 60)
    {
        ll n = rng.rnd(2, 30);
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = i == j ? 0 : rng.rnd(1, 100);
        vll ord(n);
        iota(ord.begin(), ord.end(), 0);
        rep(q, 5)
        {
            ll len = rng.rnd(1, min<ll>(n, 7) + 1), l = rng.rnd(n - len + 1);
            ll before = path_len(ord, d);
            vll keep = ord;
            ll g = opt_window(ord, l, len, d);
            if (g < 0 || before - path_len(ord, d) != g) fail("opt_window gain");
            rep(i, n) if ((i < l || i >= l + len) && ord[i] != keep[i]) fail("opt_window outside");
            ll bestw = INF;
            vll v(keep.begin() + l, keep.begin() + l + len);
            sort(v.begin(), v.end());
            do
            {
                vll tr = keep;
                rep(i, len) tr[l + i] = v[i];
                chmin(bestw, path_len(tr, d));
            } while (next_permutation(v.begin(), v.end()));
            if (path_len(ord, d) != bestw) fail("opt_window optimal");
        }
        ll before = path_len(ord, d);
        ll len = rng.rnd(1, 8);
        ll g = sweep_windows(ord, len, d);
        if (before - path_len(ord, d) != g) fail("sweep gain");
        vll q = ord;
        sort(q.begin(), q.end());
        rep(i, n) if (q[i] != i) fail("sweep perm");
        if (len >= 2 && sweep_windows(ord, len, d) != 0) fail("sweep fixed point");
    }
    cout << "ok" << endl;
}
