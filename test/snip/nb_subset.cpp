#include "base.h"
#include "pattern/nb_subset_0.inc"
#include "pattern/nb_subset_1.inc"

ll calc(const vvll& g, const vll& in)
{
    ll c = 0;
    rep(p, g.size())
    {
        ll b = INF;
        for (ll z : in)
            chmin(b, g[p][z]);
        c += b;
    }
    return c;
}

int main()
{
    {
        ll n = 30;
        Subset s(n);
        vector<char> ref(n, 0);
        rep(it, 200000)
        {
            ll x = rng.rnd(n);
            if (ref[x])
                s.del(x);
            else
                s.add(x);
            ref[x] ^= 1;
            if (it % 97 == 0)
            {
                ll c = 0;
                rep(i, n) c += ref[i];
                bool ok = (ll)s.in.size() == c && (ll)s.out.size() == n - c;
                rep(i, n)
                {
                    if (s.on[i] != ref[i])
                        ok = false;
                    const vll& a = ref[i] ? s.in : s.out;
                    if (s.pos[i] >= (ll)a.size() || a[s.pos[i]] != i)
                        ok = false;
                }
                if (!ok)
                {
                    cout << "NG subset struct" << endl;
                    return 1;
                }
            }
        }
    }
    rep(tc, 4)
    {
        ll n = 40 + tc * 20;
        vll w(n), v(n);
        ll tot = 0;
        rep(i, n)
        {
            w[i] = rng.rnd(1, 101);
            v[i] = w[i] + rng.rnd(0, 31);
            tot += w[i];
        }
        ll cap = tot / 3;
        vll dp(cap + 1, 0);
        rep(i, n) for (ll c = cap; c >= w[i]; c--) chmax(dp[c], dp[c - w[i]] + v[i]);
        ll opt = dp[cap];
        rep(md, 3)
        {
            ll sw = md * 50;
            vector<char> ini;
            ll iv = 0;
            if (md == 2)
            {
                ini.assign(n, 0);
                ll iw = 0;
                rep(i, n) if (iw + w[i] <= cap)
                {
                    iw += w[i];
                    iv += v[i];
                    ini[i] = 1;
                }
            }
            SubRes r = sa_subset(w, v, cap, timer.ms() + 150, 30, 0.5, sw, ini);
            if (r.val < iv)
            {
                cout << "NG subset ini " << r.val << " " << iv << endl;
                return 1;
            }
            ll cw = 0, cv = 0;
            rep(i, n) if (r.on[i])
            {
                cw += w[i];
                cv += v[i];
            }
            if (cw > cap || cv != r.val || r.val > opt || r.it <= 0)
            {
                cout << "NG subset consistency " << cw << " " << cap << " " << cv << " " << r.val << " " << opt << endl;
                return 1;
            }
            if (sw == 50 && r.val * 100 < opt * 95)
            {
                cout << "NG subset quality " << r.val << " " << opt << endl;
                return 1;
            }
        }
    }
    rep(tc, 6)
    {
        ll m = 14, n = 12, K = 2 + tc % 3;
        vvll g(m, vll(n));
        rep(i, m) rep(j, n) g[i][j] = rng.rnd(1, 1000);
        ll opt = INF;
        rep(b, 1 << n) if (popcnt(b) == K)
        {
            vll in;
            rep(i, n) if (b >> i & 1) in.pub(i);
            chmin(opt, calc(g, in));
        }
        KRes r = sa_kfix(g, K, timer.ms() + 100, 300, 3);
        vll q = r.in;
        sort(all(q));
        q.erase(unique(all(q)), q.end());
        if ((ll)q.size() != K || calc(g, r.in) != r.val || r.val < opt || r.val * 100 > opt * 105 || r.it <= 0)
        {
            cout << "NG kfix " << r.val << " " << opt << endl;
            return 1;
        }
    }
    {
        ll n = 60, K = 6;
        vvll g(n, vll(n));
        vll X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(1000), Y[i] = rng.rnd(1000);
        rep(i, n) rep(j, n) g[i][j] = llround(hypot(X[i] - X[j], Y[i] - Y[j]));
        vll in(K);
        iota(all(in), 0);
        ll base = calc(g, in);
        KRes r = sa_kfix(g, K, timer.ms() + 200, 300, 3);
        if (calc(g, r.in) != r.val || r.val > base)
        {
            cout << "NG kfix big " << r.val << " " << base << endl;
            return 1;
        }
    }
    cout << "ok nb_subset" << lf;
}
