#include "base.h"

int main()
{
    ll n;
    cin >> n;
    vll x(n), y(n), r(n);
    rep(i, n) cin >> x[i] >> y[i] >> r[i];
    rep(i, n) cout << x[i] << " " << y[i] << " " << x[i] + 1 << " " << y[i] + 1 << lf;
}
