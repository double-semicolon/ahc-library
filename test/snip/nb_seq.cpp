#include "base.h"
#include "pattern/nb_seq_0.inc"

ll brute(ll n, const vll& a, const vll& op)
{
    vector<char> vis(n * n, 0);
    ll x = 0, y = 0, s = a[0];
    vis[0] = 1;
    for (ll o : op)
    {
        ll X = x + dx[o], Y = y + dy[o];
        if (0 <= X && X < n && 0 <= Y && Y < n)
            x = X, y = Y;
        if (!vis[x * n + y])
        {
            vis[x * n + y] = 1;
            s += a[x * n + y];
        }
    }
    return s;
}

int main()
{
    rep(tc, 30)
    {
        ll n = rng.rnd(2, 8), len = rng.rnd(1, 40);
        vll a(n * n);
        rep(i, n * n) a[i] = rng.rnd(1, 100);
        Seq s(n, a, len);
        rep(it, 3000)
        {
            ll t = rng.rnd(len), e = rng.rnd(t + 1, len + 1), k = rng.rnd(3);
            if (k == 0)
                for (ll i = t; i < e; i++)
                    s.nop[i] = rng.rnd(4);
            else if (k == 1)
                swap(s.nop[t], s.nop[e - 1]);
            else
                s.fill(t, e, rng.rnd(1, 50));
            ll nv = s.run(t);
            if (nv != brute(n, a, s.nop))
            {
                cout << "NG seq run " << nv << " " << brute(n, a, s.nop) << endl;
                return 1;
            }
            if (rng.rnd(2))
            {
                s.commit(t);
                bool ok = s.op == s.nop && s.ps[len] == nv;
                vll fv(n * n, INF);
                ll x = 0, y = 0;
                fv[0] = 0;
                rep(i, len)
                {
                    ll X = x + dx[s.op[i]], Y = y + dy[s.op[i]];
                    if (0 <= X && X < n && 0 <= Y && Y < n)
                        x = X, y = Y;
                    chmin(fv[x * n + y], i + 1);
                    if (s.px[i + 1] != x || s.py[i + 1] != y)
                        ok = false;
                }
                if (fv != s.fv)
                    ok = false;
                if (!ok)
                {
                    cout << "NG seq commit" << endl;
                    return 1;
                }
            }
            else
                for (ll i = t; i < e; i++)
                    s.nop[i] = s.op[i];
        }
    }
    {
        ll n = 15, len = 100;
        vll a(n * n);
        rep(i, n * n) a[i] = rng.rnd(1, 100);
        ll base = 0;
        rep(q, 20)
        {
            vll op(len);
            rep(i, len) op[i] = rng.rnd(4);
            base += brute(n, a, op);
        }
        base /= 20;
        array<ll, 4> prs[5] = {{1, 1, 1, 1}, {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
        rep(j, 5)
        {
            SeqRes r = sa_seq(n, a, len, timer.ms() + 200, 30, 1, prs[j]);
            if (r.val != brute(n, a, r.op) || (ll)r.op.size() != len || r.it <= 0)
            {
                cout << "NG seq sa " << j << " " << r.val << " " << brute(n, a, r.op) << endl;
                return 1;
            }
            if (j == 0 && r.val * 10 < base * 13)
            {
                cout << "NG seq quality " << r.val << " " << base << endl;
                return 1;
            }
        }
    }
    cout << "ok nb_seq" << lf;
}
