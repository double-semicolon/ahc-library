#include "base.h"
#include "src/route/tsp_0.inc"
int main()
{
    rep(it, 20)
    {
        ll n = rng.rnd(1, 30);
        vll x(n), y(n);
        rep(i, n) x[i] = rng.rnd(1000), y[i] = rng.rnd(1000);
        vll p = tour(x, y, timer.ms() + 10);
        vll c = p;
        sort(c.begin(), c.end());
        rep(i, n) if (c[i] != i || p[0] != 0)
        {
            cout << "NG" << endl;
            return 1;
        }
    }
    cout << "ok" << endl;
}
