#include "base.h"
#include "pattern/nb_rect_0.inc"
#include "pattern/nb_rect_1.inc"
#include "pattern/nb_rect_2.inc"

RectSA gen(ll w, ll n)
{
    set<pll> st;
    vector<ll> px, py, r;
    while ((ll)st.size() < n)
    {
        ll x = rng.rnd(w), y = rng.rnd(w);
        if (st.insert({x, y}).second)
            px.pub(x), py.pub(y);
    }
    set<ll> cs;
    while ((ll)cs.size() < n - 1)
        cs.insert(rng.rnd(1, w * w));
    ll pv = 0;
    for (ll c : cs)
        r.pub(c - pv), pv = c;
    r.pub(w * w - pv);
    return RectSA(w, px, py, r);
}

bool valid(const RectSA& sa)
{
    vvll g(sa.w, vll(sa.w, -1));
    rep(i, sa.n)
    {
        const Rect& t = sa.b[i];
        if (t.x1 < 0 || t.y1 < 0 || t.x2 > sa.w || t.y2 > sa.w || t.x1 >= t.x2 || t.y1 >= t.y2)
            return false;
        rep(x, t.x1, t.x2) rep(y, t.y1, t.y2)
        {
            if (g[x][y] != -1)
                return false;
            g[x][y] = i;
        }
        if (g[sa.px[i]][sa.py[i]] != i)
            return false;
    }
    return true;
}

int main()
{
    {
        RectSA sa = gen(5, 1);
        rep(it, 200000)
        {
            Rect p, q;
            p.x1 = rng.rnd(0, 6), p.x2 = rng.rnd(p.x1 + 1, 8), p.y1 = rng.rnd(0, 6), p.y2 = rng.rnd(p.y1 + 1, 8);
            q.x1 = rng.rnd(0, 6), q.x2 = rng.rnd(q.x1 + 1, 8), q.y1 = rng.rnd(0, 6), q.y2 = rng.rnd(q.y1 + 1, 8);
            bool e = false;
            rep(x, 8) rep(y, 8) if (p.x1 <= x && x < p.x2 && p.y1 <= y && y < p.y2 && q.x1 <= x && x < q.x2 && q.y1 <= y && y < q.y2) e = true;
            if (sa.hit(p, q) != e)
            {
                cout << "NG hit" << endl;
                return 1;
            }
        }
    }
    ll mode[4][2] = {{80, 15}, {100, 0}, {0, 100}, {0, 0}};
    rep(tc, 60)
    {
        ll w = rng.rnd(2, 13), n = rng.rnd(1, min(8LL, w * w) + 1);
        RectSA sa = gen(w, n);
        sa.pe = mode[tc % 4][0], sa.pm = mode[tc % 4][1];
        if (!valid(sa))
        {
            cout << "NG init" << endl;
            return 1;
        }
        double ini = sa.full();
        sa.anneal(timer.ms() + 8, 0.1, 0.001);
        if (!valid(sa) || abs(sa.cost - sa.full()) > 1e-6 || sa.cost > ini + 1e-9)
        {
            cout << "NG small " << tc << " " << sa.cost << " " << sa.full() << " " << ini << endl;
            return 1;
        }
    }
    rep(m, 2)
    {
        RectSA sa = gen(1000, 50);
        sa.pe = mode[m][0], sa.pm = mode[m][1];
        double ini = sa.full();
        ll it = sa.anneal(timer.ms() + 300, 0.1, 0.001);
        if (!valid(sa) || abs(sa.cost - sa.full()) > 1e-6 || it < 1000)
        {
            cout << "NG big " << m << " " << sa.cost << " " << sa.full() << " " << it << endl;
            return 1;
        }
        if (sa.cost > ini * 0.5)
        {
            cout << "NG improve " << m << " " << ini << " " << sa.cost << " " << it << endl;
            return 1;
        }
    }
    rep(tc, 60)
    {
        ll w = rng.rnd(2, 13), n = rng.rnd(1, min(8LL, w * w) + 1);
        RectSA g = gen(w, n);
        RectPush sa(w, g.px, g.py, g.r);
        sa.pe = mode[tc % 4][0], sa.pm = mode[tc % 4][1];
        double ini = sa.full();
        ll it = tc % 2 ? sa.anneal_push(timer.ms() + 8, 0.1, 0.001) : sa.anneal_push(0, 0.1, 0.001, 20000);
        if (!valid(sa) || abs(sa.cost - sa.full()) > 1e-6 || sa.cost > ini + 1e-9 || (tc % 2 == 0 && it != 20224))
        {
            cout << "NG push small " << tc << " " << sa.cost << " " << sa.full() << " " << ini << " " << it << endl;
            return 1;
        }
    }
    {
        RectSA g = gen(1000, 50);
        RectPush c(1000, g.px, g.py, g.r);
        double ini = c.full();
        c.anneal_push(0, 0.1, 0.001, 300000);
        if (!valid(c) || abs(c.cost - c.full()) > 1e-6 || c.cost > ini * 0.5)
        {
            cout << "NG push big " << ini << " " << c.cost << " " << c.full() << endl;
            return 1;
        }
    }
    rep(tc, 80)
    {
        ll k = tc < 60 ? rng.rnd(2, 6) : 10, n = tc < 60 ? rng.rnd(k, 15) : 200;
        vll a(n);
        rep(i, n) a[i] = rng.rnd(1, 101);
        SplitSA sa(a, k);
        vvll dp(k + 1, vll(n + 1, INF));
        dp[0][0] = 0;
        rep(j, k) rep(l, n) if (dp[j][l] < INF) rep(r, l + 1, n + 1) chmin(dp[j + 1][r], dp[j][l] + sa.f(l, r));
        ll ini = sa.full();
        ll it = sa.anneal(timer.ms() + (tc < 60 ? 5 : 40), 3000, 30);
        bool okc = sa.c[0] == 0 && sa.c[k] == n;
        rep(j, k) if (sa.c[j] >= sa.c[j + 1]) okc = false;
        if (!okc || sa.cost != sa.full() || sa.cost > ini || sa.cost < dp[k][n] || (tc >= 60 && sa.cost * 100 > dp[k][n] * 103))
        {
            cout << "NG split " << tc << " " << ini << " " << sa.cost << " " << dp[k][n] << " " << it << endl;
            return 1;
        }
    }
    cout << "ok nb_rect" << lf;
}
