#include "base.h"
#include "pattern/mcts_0.inc"
#include "pattern/mcts_1.inc"
#include "pattern/mcts_2.inc"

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
    ll sg = 0, sm = 0;
    rep(sd, 6)
    {
        Rng cr;
        cr.seed(1000 + sd * 7919);
        rep(i, 10) cr.next();
        int cols[St::N];
        rep(i, St::N) cols[i] = cr.rnd(St::C);
        St a;
        while (!a.done())
            a.put(pol_greedy(a, cols[a.turn]), cols[a.turn]);
        St b = solve(cols, 100, 1e18, 0.3);
        if (!valid(a, cols) || !valid(b, cols))
        {
            cout << "NG rule " << sd << endl;
            return 1;
        }
        sg += a.sc, sm += b.sc;
    }
    if (sm < sg)
    {
        cout << "NG mcts " << sm << " < greedy " << sg << endl;
        return 1;
    }
    {
        int cols[St::N];
        rep(i, St::N) cols[i] = rng.rnd(St::C);
        double t0 = timer.ms();
        St d = solve(cols, 1000000000, t0 + 300, 0.3);
        double el = timer.ms() - t0;
        if (!valid(d, cols) || el > 2000)
        {
            cout << "NG time " << el << endl;
            return 1;
        }
    }
    cout << "ok mcts greedy=" << sg << " mcts=" << sm << lf;
}
