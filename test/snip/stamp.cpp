#include "core/stamp.h"

int main()
{
    rep(it, 200)
    {
        ll n = rng.rnd(1, 12);
        vvll g(n);
        rep(e, rng.rnd(0, 2 * n))
        {
            ll a = rng.rnd(n), b = rng.rnd(n);
            g[a].push_back(b);
        }
#include "src/core/stamp_0.inc"
        vvll d(n, vll(n, 0));
        rep(i, n) d[i][i] = 1;
        rep(i, n) for (ll j : g[i]) d[i][j] = 1;
        rep(k, n) rep(i, n) rep(j, n) if (d[i][k] && d[k][j]) d[i][j] = 1;
        rep(i, n)
        {
            ll c = 0;
            rep(j, n) c += d[i][j];
            if (c != res[i])
            {
                cout << "NG" << endl;
                return 1;
            }
        }
    }
    cout << "ok" << endl;
}
