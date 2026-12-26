#include "base.h"

int main()
{
    ll m = 1000, k = 50;
    vll a(m), b(m), c(m), d(m);
    rep(i, m) cin >> a[i] >> b[i] >> c[i] >> d[i];
    cout << k;
    rep(i, k) cout << " " << i + 1;
    cout << lf;
    cout << 2 * k + 2 << " 400 400";
    rep(i, k) cout << " " << a[i] << " " << b[i];
    rep(i, k) cout << " " << c[i] << " " << d[i];
    cout << " 400 400" << lf;
    return 0;
}
