#include "base.h"
#include "pattern/local_score_0.inc"

ll judge(const string& ops)
{
    if ((ll)ops.size() > in.t) return 0;
    ll i = in.si, j = in.sj;
    set<pll> seen;
    seen.insert({i, j});
    for (char c : ops)
    {
        size_t d = string("UDLR").find(c);
        if (d == string::npos) return 0;
        i += d == 0 ? -1 : d == 1 ? 1 : 0;
        j += d == 2 ? -1 : d == 3 ? 1 : 0;
        if (min(i, j) < 0 || max(i, j) >= in.n || in.g[i][j] == '#') return 0;
        seen.insert({i, j});
    }
    ll sc = 0;
    for (auto [x, y] : seen) sc += in.a[x][y];
    return sc;
}

int main()
{
    ios::sync_with_stdio(false);
    rng.seed(1225);
    ll pos = 0, zero = 0;
    rep(tc, 300)
    {
        ll n = rng.rnd(1, 9), t = rng.rnd(0, 30);
        vs g(n, string(n, '.'));
        rep(i, n) rep(j, n) if (rng.rnd(100) < 10) g[i][j] = '#';
        ll si = rng.rnd(n), sj = rng.rnd(n);
        g[si][sj] = '.';
        stringstream is;
        is << n << " " << t << " " << si << " " << sj << lf;
        rep(i, n) is << g[i] << lf;
        rep(i, n)
        {
            rep(j, n) is << (g[i][j] == '#' ? 0 : rng.rnd(1, 100)) << " ";
            is << lf;
        }
        auto b0 = cin.rdbuf(is.rdbuf());
        in.read();
        cin.rdbuf(b0);
        if (in.n != n || in.t != t || in.si != si || in.sj != sj || in.g != g) return cout << "NG read" << endl, 1;
        rep(k, 20)
        {
            string ops;
            ll len = rng.rnd(0, t + 3), ci = si, cj = sj;
            rep(q, len)
            {
                ll d = rng.rnd(4);
                if (rng.rnd(100) < 90)
                    rep(z, 8)
                    {
                        ll ni = ci + (d == 0 ? -1 : d == 1 ? 1 : 0), nj = cj + (d == 2 ? -1 : d == 3 ? 1 : 0);
                        if (min(ni, nj) >= 0 && max(ni, nj) < n && g[ni][nj] != '#') break;
                        d = rng.rnd(4);
                    }
                ci += d == 0 ? -1 : d == 1 ? 1 : 0, cj += d == 2 ? -1 : d == 3 ? 1 : 0;
                ops += "UDLR"[d];
            }
            if (rng.rnd(50) == 0) ops += 'X';
            ll a = calc_score(ops), b = judge(ops);
            if (a != b) return cout << "NG " << tc << " " << ops << " " << a << " " << b << endl, 1;
            (a > 0 ? pos : zero)++;
        }
    }
    if (pos < 500 || zero < 500) return cout << "NG mix " << pos << " " << zero << endl, 1;
    stringstream es;
    auto b2 = cerr.rdbuf(es.rdbuf());
    show_score("");
    cerr.rdbuf(b2);
    if (es.str() != "Score = " + to_string(in.a[in.si][in.sj]) + "\n") return cout << "NG show" << endl, 1;
    cout << "ok" << endl;
    return 0;
}
