#include "core/rand_util.h"

int main()
{
    rep(it, 300)
    {
        ll n = rng.rnd(2, 12);
        vector<double> w(n);
        rep(i, n) w[i] = rng.rnd01() + 0.1;
#include "src/core/rand_util_0.inc"
        vll s = ord;
        sort(s.begin(), s.end());
        bool ok = true;
        rep(i, n) ok &= s[i] == i;
        ok &= 0 <= i1 && i1 < n && 0 <= i2 && i2 < n;
        ok &= ks.size() == 2 && ks[0] != ks[1] && 0 <= ks[0] && ks[0] < n && 0 <= ks[1] && ks[1] < n;
        ok &= a != b && 0 <= a && a < n && 0 <= b && b < n;
        ok &= 0 <= l && l < r && r <= n;
        ok &= abs(z) < 20;
        if (!ok)
        {
            cout << "NG" << endl;
            return 1;
        }
    }
    cout << "ok" << endl;
}
