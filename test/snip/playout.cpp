#include "base.h"
#include "pattern/playout_0.inc"
#include "pattern/playout_1.inc"
#include "pattern/playout_2.inc"

ll naive(const St& s)
{
    int seen[St::N] = {};
    ll res = 0;
    rep(v, St::N)
    {
        if (seen[v] || s.g[v] < 0)
            continue;
        vector<int> q = {(int)v};
        seen[v] = 1;
        rep(i, q.size())
        {
            int c = q[i] / St::H, r = q[i] % St::H;
            int dc[4] = {1, -1, 0, 0}, dr[4] = {0, 0, 1, -1};
            rep(d, 4)
            {
                int nc = c + dc[d], nr = r + dr[d];
                if (nc < 0 || nc >= St::W || nr < 0 || nr >= St::H)
                    continue;
                int u = nc * St::H + nr;
                if (seen[u] || s.g[u] != s.g[v])
                    continue;
                seen[u] = 1;
                q.pub(u);
            }
        }
        res += (ll)q.size() * q.size();
    }
    return res;
}

bool valid(const St& s, const int* cols)
{
    if (!s.done())
        return false;
    St x;
    rep(t, St::N)
    {
        int c = s.mv[t];
        if (c < 0 || c >= St::W || !x.can(c))
            return false;
        x.put(c, cols[t]);
        if (x.sc != naive(x))
            return false;
    }
    return x.sc == s.sc;
}

int main()
{
    ll sg = 0, sp = 0, sr = 0;
    rep(sd, 8)
    {
        Rng cr;
        cr.seed(1000 + sd * 7919);
        rep(i, 10) cr.next();
        int cols[St::N];
        rep(i, St::N) cols[i] = cr.rnd(St::C);
        St a;
        while (!a.done())
            a.put(pol_greedy(a, cols[a.turn]), cols[a.turn]);
        St b = play(cols, 30, 1e18, pol_greedy);
        St c = play(cols, 2, 1e18, pol_rand);
        if (!valid(a, cols) || !valid(b, cols) || !valid(c, cols))
        {
            cout << "NG rule " << sd << endl;
            return 1;
        }
        sg += a.sc, sp += b.sc, sr += c.sc;
    }
    if (sp < sg)
    {
        cout << "NG playout " << sp << " < greedy " << sg << endl;
        return 1;
    }
    {
        int cols[St::N];
        rep(i, St::N) cols[i] = rng.rnd(St::C);
        double t0 = timer.ms();
        St d = play(cols, 1000000000, t0 + 300, pol_greedy);
        double el = timer.ms() - t0;
        if (!valid(d, cols) || el > 2000)
        {
            cout << "NG time " << el << endl;
            return 1;
        }
    }
    cout << "ok playout greedy=" << sg << " playout=" << sp << " rand=" << sr << lf;
}
