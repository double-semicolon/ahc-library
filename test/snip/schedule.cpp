#include "sa/sa.h"
struct R0
{
    ll best;
    vll bo, bg, mc;
};
R0 s0(ll n, ll m, const vll& t, const vll& dl, double TL)
{
    timer.reset();
#include "pattern/schedule_0.inc"
    return {best, bo, bg, mc};
}
struct R1
{
    ll best;
    vll bp, bg;
};
R1 s1(ll n, ll m, const vll& t, const vvll& g, double TL)
{
    timer.reset();
#include "pattern/schedule_1.inc"
    return {best, bp, bg};
}
ll ev0(ll m, const vll& t, const vll& dl, const vll& o)
{
    vll fr(m, 0);
    ll s = 0;
    for (ll i : o)
    {
        ll k = min_element(fr.begin(), fr.end()) - fr.begin();
        fr[k] += t[i];
        s += max(0LL, fr[k] - dl[i]);
    }
    return s;
}
ll ev1(ll n, ll m, const vll& t, const vvll& g, const vll& pr)
{
    vll dg(n, 0), en(n, -1), st(n, -1);
    rep(a, n) for (ll b : g[a]) dg[b]++;
    ll done = 0, now = 0, fr = m;
    while (done < n)
    {
        rep(i, n) if (st[i] >= 0 && en[i] == now)
        {
            en[i] = -2;
            done++;
            fr++;
            for (ll b : g[i]) dg[b]--;
        }
        while (fr > 0)
        {
            ll x = -1;
            rep(i, n) if (st[i] < 0 && dg[i] == 0 && (x < 0 || pr[i] < pr[x])) x = i;
            if (x < 0) break;
            st[x] = now;
            en[x] = now + t[x];
            fr--;
        }
        if (done == n) break;
        ll nx = INF;
        rep(i, n) if (en[i] > now) chmin(nx, en[i]);
        now = nx;
    }
    return now;
}
int main()
{
    rng.seed(1225);
    rep(tc, 6)
    {
        ll n = tc < 3 ? 7 : 60, m = tc < 3 ? 2 : 4;
        vll t(n), dl(n);
        ll tot = 0;
        rep(i, n) t[i] = rng.rnd(1, 30), tot += t[i];
        rep(i, n) dl[i] = t[i] + rng.rnd(tot / m + 1);
        vll e(n);
        iota(e.begin(), e.end(), 0);
        sort(e.begin(), e.end(), [&](ll a, ll b) { return dl[a] < dl[b]; });
        ll edd = ev0(m, t, dl, e);
        auto r = s0(n, m, t, dl, 150);
        vll c = r.bo;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) return cout << "NG perm0" << endl, 1;
        if (ev0(m, t, dl, r.bo) != r.best) return cout << "NG best0" << endl, 1;
        if (r.best > edd) return cout << "NG edd" << endl, 1;
        ll s = 0;
        vector<vpll> iv(m);
        rep(i, n)
        {
            if (r.mc[i] < 0 || r.mc[i] >= m || r.bg[i] < 0) return cout << "NG mc" << endl, 1;
            iv[r.mc[i]].pub({r.bg[i], r.bg[i] + t[i]});
            s += max(0LL, r.bg[i] + t[i] - dl[i]);
        }
        if (s != r.best) return cout << "NG sched0 " << s << " " << r.best << endl, 1;
        rep(k, m)
        {
            sort(iv[k].begin(), iv[k].end());
            rep(x, 1, iv[k].size()) if (iv[k][x].fi < iv[k][x - 1].se) return cout << "NG overlap0" << endl, 1;
        }
        if (n == 7)
        {
            vll p(n);
            iota(p.begin(), p.end(), 0);
            ll opt = INF;
            do chmin(opt, ev0(m, t, dl, p));
            while (next_permutation(p.begin(), p.end()));
            if (r.best != opt) return cout << "NG opt0 " << r.best << " " << opt << endl, 1;
        }
        cerr << "s0 n " << n << " edd " << edd << " sa " << r.best << endl;
    }
    rep(tc, 6)
    {
        ll n = tc < 3 ? 7 : 60, m = tc < 3 ? 2 : 4;
        vll t(n);
        vvll g(n);
        ll tot = 0;
        rep(i, n) t[i] = rng.rnd(1, 30), tot += t[i];
        rep(b, 1, n) rep(z, 2) if (rng.rnd(2))
        {
            ll a = rng.rnd(b);
            if (find(g[a].begin(), g[a].end(), b) == g[a].end()) g[a].pub(b);
        }
        auto r = s1(n, m, t, g, 150);
        vll c = r.bp;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i) return cout << "NG perm1" << endl, 1;
        if (ev1(n, m, t, g, r.bp) != r.best) return cout << "NG best1 " << ev1(n, m, t, g, r.bp) << " " << r.best << endl, 1;
        ll en = 0;
        vpll evs;
        rep(i, n)
        {
            if (r.bg[i] < 0) return cout << "NG bg1" << endl, 1;
            chmax(en, r.bg[i] + t[i]);
            evs.pub({r.bg[i], 1});
            evs.pub({r.bg[i] + t[i], -1});
        }
        if (en != r.best) return cout << "NG end1" << endl, 1;
        rep(a, n) for (ll b : g[a]) if (r.bg[b] < r.bg[a] + t[a]) return cout << "NG dep1" << endl, 1;
        sort(evs.begin(), evs.end());
        ll use = 0;
        for (auto [x, d] : evs)
        {
            use += d;
            if (use > m) return cout << "NG over1" << endl, 1;
        }
        if ((en * m) < tot) return cout << "NG lb1" << endl, 1;
        if (n == 7)
        {
            vll p(n);
            iota(p.begin(), p.end(), 0);
            ll opt = INF;
            do chmin(opt, ev1(n, m, t, g, p));
            while (next_permutation(p.begin(), p.end()));
            if (r.best != opt) return cout << "NG opt1 " << r.best << " " << opt << endl, 1;
        }
        cerr << "s1 n " << n << " lb " << (tot + m - 1) / m << " sa " << r.best << endl;
    }
    cout << "ok" << endl;
    return 0;
}
