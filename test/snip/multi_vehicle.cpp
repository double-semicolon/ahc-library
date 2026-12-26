#include "base.h"
#include "pattern/multi_vehicle_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
ll brute(ll k, ll cap, const vvll &d, const vll &w)
{
    ll m = d.size() - 1, full = 1LL << m;
    vvll h(full, vll(m, INF));
    vll one(full, INF);
    one[0] = 0;
    rep(i, m) h[1LL << i][i] = d[0][i + 1];
    rep(s, 1, full)
    {
        ll ws = 0;
        rep(i, m) if (s >> i & 1) ws += w[i + 1];
        rep(i, m)
        {
            if (!(s >> i & 1) || h[s][i] >= INF)
                continue;
            if (ws <= cap)
                one[s] = min(one[s], h[s][i] + d[i + 1][0]);
            rep(j, m) if (!(s >> j & 1)) h[s | 1LL << j][j] = min(h[s | 1LL << j][j], h[s][i] + d[i + 1][j + 1]);
        }
    }
    vll cur(full, INF);
    cur[0] = 0;
    rep(c, k)
    {
        vll nx(full, INF);
        rep(s, full)
        {
            if (cur[s] >= INF)
                continue;
            ll rest = (full - 1) ^ s;
            for (ll t = rest;; t = (t - 1) & rest)
            {
                if (one[t] < INF)
                    nx[s | t] = min(nx[s | t], cur[s] + one[t]);
                if (t == 0)
                    break;
            }
        }
        cur = nx;
    }
    return cur[full - 1];
}
void verify(MultiRoute &s, bool feas)
{
    vll cnt(s.n);
    ll tot = 0;
    rep(v, s.k)
    {
        ll p = 0, l = 0, ws = 0;
        for (ll x : s.r[v])
        {
            if (x <= 0 || x >= s.n)
                fail("range");
            cnt[x]++;
            l += s.d[p][x];
            ws += s.w[x];
            p = x;
        }
        l += s.d[p][0];
        if (l != s.len[v])
            fail("len");
        if (ws != s.load[v])
            fail("load");
        if (feas && ws > s.cap)
            fail("cap");
        tot += l;
    }
    rep(i, 1, s.n) if (cnt[i] != 1) fail("count");
    if (tot != s.sc)
        fail("sc");
}
int main()
{
    ll same = 0, done = 0, cases = 60;
    rep(it, cases)
    {
        ll n = rng.rnd(5, 9), k = rng.rnd(2, 4);
        vll x(n), y(n), w(n);
        rep(i, n) x[i] = rng.rnd(100), y[i] = rng.rnd(100), w[i] = i ? rng.rnd(1, 10) : 0;
        vvll d(n, vll(n));
        rep(i, n) rep(j, n) d[i][j] = llround(hypot(x[i] - x[j], y[i] - y[j]));
        if (it % 4 == 1)
            rep(i, n) d[i][0] = 0;
        ll tw = 0, mw = 0;
        rep(i, n) tw += w[i], mw = max(mw, w[i]);
        ll cap = max(mw, tw * (it % 3 == 0 ? 20 : 13) / (10 * k) + 1);
        MultiRoute s(k, cap, d, w);
        s.init();
        bool feas = true;
        rep(v, k) if (s.load[v] > cap) feas = false;
        verify(s, feas);
        ll first = s.sc;
        rep(b, 3)
        {
            s.run(timer.ms() + 8, 20, 0.5);
            if (s.bs != s.sc)
                fail("delta");
            verify(s, feas);
            if (s.sc > first)
                fail("worse than init");
        }
        if (!feas)
            continue;
        done++;
        ll opt = brute(k, cap, d, w);
        if (s.sc < opt)
            fail("below opt");
        if (s.sc == opt)
            same++;
    }
    if (done < cases * 8 / 10)
        fail("few feasible " + to_string(done));
    if (same < done * 8 / 10)
        fail("opt " + to_string(same) + "/" + to_string(done));
    cout << "ok " << same << "/" << done << endl;
}
