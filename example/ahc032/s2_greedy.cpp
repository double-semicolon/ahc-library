#include "base.h"

const ll P = 998244353;
const ll N = 9, M = 20, K = 81;
ll b[N][N], st[M][3][3];

int main() {
    ll n, m, k;
    cin >> n >> m >> k;
    rep(i, N) rep(j, N) cin >> b[i][j];
    rep(s, M) rep(i, 3) rep(j, 3) cin >> st[s][i][j];
    vector<array<ll, 3>> ans;
    rep(l, K) {
        ll bd = 0, bs = -1, bp = 0, bq = 0;
        rep(s, M) rep(p, N - 2) rep(q, N - 2) {
            ll d = 0;
            rep(i, 3) rep(j, 3) d += (b[p + i][q + j] + st[s][i][j]) % P - b[p + i][q + j];
            if (chmax(bd, d)) bs = s, bp = p, bq = q;
        }
        if (bs < 0) break;
        rep(i, 3) rep(j, 3) b[bp + i][bq + j] = (b[bp + i][bq + j] + st[bs][i][j]) % P;
        ans.push_back({bs, bp, bq});
    }
    clf(ans.size());
    for (auto& x : ans) cout << x[0] << " " << x[1] << " " << x[2] << lf;
    return 0;
}
