#include "base.h"
#include "pattern/nb_assign_0.inc"
bool valid(const Assign& s)
{
    vll t(s.K), c(s.K);
    rep(i, s.n)
    {
        if (s.g[i] < 0 || s.g[i] >= s.K)
            return false;
        t[s.g[i]] += s.w[i];
        c[s.g[i]]++;
    }
    rep(k, s.K) if (t[k] != s.tot[k] || c[k] != s.cnt[k] || c[k] > s.cap) return false;
    return s.cur == s.calc();
}
int main()
{
    rep(cs, 40)
    {
        ll n = 4 + rng.rnd(30), K = 2 + rng.rnd(5), cap = (n + K - 1) / K + rng.rnd(3);
        vll w(n);
        rep(i, n) w[i] = rng.rnd(1, 1000);
        Assign s(w, K, cap);
        rep(it, 3000)
        {
            if (rng.rnd(2))
            {
                ll i = rng.rnd(n), b = rng.rnd(K);
                if (b == s.g[i] || s.cnt[b] >= cap)
                    continue;
                s.cur += s.d_move(i, b);
                s.do_move(i, b);
            }
            else
            {
                ll i = rng.rnd(n), j = rng.rnd(n);
                if (s.g[i] == s.g[j])
                    continue;
                s.cur += s.d_swap(i, j);
                s.do_swap(i, j);
            }
            if (!valid(s))
            {
                cout << "NG diff" << endl;
                return 1;
            }
        }
    }
    rep(cs, 5)
    {
        ll n = 8, K = 3, cap = 3 + rng.rnd(2);
        vll w(n);
        rep(i, n) w[i] = rng.rnd(1, 100);
        ll opt = INF;
        rep(m, 6561)
        {
            vll t(K), c(K);
            ll x = m;
            rep(i, n)
            {
                t[x % 3] += w[i];
                c[x % 3]++;
                x /= 3;
            }
            if (*maxel(c) > cap)
                continue;
            chmin(opt, t[0] * t[0] + t[1] * t[1] + t[2] * t[2]);
        }
        Assign s = sa_assign(w, K, cap, timer.ms() + 60, 3000, 1);
        if (!valid(s) || s.cur != opt)
        {
            cout << "NG opt " << s.cur << " " << opt << endl;
            return 1;
        }
    }
    ll n = 200, K = 10;
    vll w(n);
    rep(i, n) w[i] = rng.rnd(1, 1000001);
    vvll prs = {{50, 50}, {0, 1}, {1, 0}};
    for (ll cap : {20, 30})
        for (vll pr : prs)
        {
            Assign a(w, K, cap);
            ll d0 = *maxel(a.tot) - *minel(a.tot);
            Assign s = sa_assign(w, K, cap, timer.ms() + 250, 1e11, 1e4, pr);
            ll d1 = *maxel(s.tot) - *minel(s.tot);
            if (!valid(s) || s.cur > a.cur || (pr[1] > 0 && d1 * 20 > d0))
            {
                cout << "NG sa " << cap << " " << pr[0] << " " << d0 << " " << d1 << endl;
                return 1;
            }
        }
    cout << "ok nb_assign" << lf;
}
