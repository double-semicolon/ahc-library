#include "base.h"
#define main sol_main
#include "pattern/sim_state_0.inc"
#undef main

ll judge(ll n, ll t, ll i, ll j, const vs& g, const vvll& a, const string& ops)
{
    if ((ll)ops.size() > t) return -1;
    set<pll> seen;
    seen.insert({i, j});
    ll sc = a[i][j];
    for (char c : ops)
    {
        if (c == 'U')
            i--;
        else if (c == 'D')
            i++;
        else if (c == 'L')
            j--;
        else if (c == 'R')
            j++;
        else
            return -1;
        if (i < 0 || i >= n || j < 0 || j >= n || g[i][j] == '#') return -1;
        if (seen.insert({i, j}).se) sc += a[i][j];
    }
    return sc;
}

int main()
{
    ios::sync_with_stdio(false);
    rng.seed(1225);
    ll tot = 0, stay = 0;
    rep(tc, 40)
    {
        ll n = rng.rnd(1, 16), t = rng.rnd(0, 5 * n + 1);
        vs g(n, string(n, '.'));
        rep(i, n) rep(j, n) if (rng.rnd(100) < 15) g[i][j] = '#';
        ll si = rng.rnd(n), sj = rng.rnd(n);
        g[si][sj] = '.';
        vvll a = makev<ll>(n, n, 0LL);
        rep(i, n) rep(j, n) if (g[i][j] == '.') a[i][j] = rng.rnd(1, 100);
        stringstream is, os, es;
        is << n << " " << t << " " << si << " " << sj << lf;
        rep(i, n) is << g[i] << lf;
        rep(i, n)
        {
            rep(j, n) is << a[i][j] << " ";
            is << lf;
        }
        auto b0 = cin.rdbuf(is.rdbuf());
        auto b1 = cout.rdbuf(os.rdbuf());
        auto b2 = cerr.rdbuf(es.rdbuf());
        ll rc = sol_main();
        cin.rdbuf(b0), cout.rdbuf(b1), cerr.rdbuf(b2);
        cin.clear();
        if (rc != 0) return cout << "NG rc" << endl, 1;
        string ops;
        getline(os, ops);
        ll sc = judge(n, t, si, sj, g, a, ops);
        if (sc < 0) return cout << "NG illegal " << tc << endl, 1;
        string w, eq;
        ll mine;
        es >> w >> eq >> mine;
        if (w != "Score" || eq != "=" || mine != sc) return cout << "NG score " << tc << " " << mine << " " << sc << endl, 1;
        if (replay(ops) != sc) return cout << "NG replay " << tc << endl, 1;
        if (t > 0 && replay(ops + "U") >= 0 && (ll)ops.size() == t) return cout << "NG over " << tc << endl, 1;
        if (replay("X") != -1) return cout << "NG char" << endl, 1;
        tot += sc, stay += a[si][sj];
    }
    if (tot < stay * 5) return cout << "NG weak " << tot << " " << stay << endl, 1;
    cout << "ok" << endl;
    return 0;
}
