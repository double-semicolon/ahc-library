#include "base.h"

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m;
    cin >> n >> m;
    vvll c(n, vll(n));
    vvin(c, n, n);
    rep(i, n)
    {
        rep(j, n) cout << c[i][j] << (j + 1 < n ? " " : "");
        cout << lf;
    }
    return 0;
}
