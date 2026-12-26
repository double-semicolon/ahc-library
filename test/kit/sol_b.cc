#include "base.h"

int main(int argc, char** argv) {
    double tl = argc > 1 ? atof(argv[1]) : 100;
    if (getenv("KIT_TL")) tl = atof(getenv("KIT_TL"));
    ll n, w;
    cin >> n >> w;
    vector<double> x(n), y(n);
    rep(i, n) cin >> x[i] >> y[i];
    auto d = [&](ll a, ll b) { return hypot(x[a] - x[b], y[a] - y[b]); };
    vll o;
    vb used(n);
    ll cur = 0;
    rep(k, n) {
        o.pub(cur);
        used[cur] = true;
        ll nx = -1;
        rep(j, n) if (!used[j] && (nx < 0 || d(cur, j) < d(cur, nx))) nx = j;
        cur = nx;
    }
    ll iter = 0;
    while (timer.ms() < tl) {
        iter++;
        ll i = rng.rnd(n), j = rng.rnd(n);
        if (i > j) swap(i, j);
        if (j - i < 1 || j - i >= n - 1) continue;
        ll a = o[(i + n - 1) % n], b = o[i], c = o[j], e = o[(j + 1) % n];
        if (d(a, c) + d(b, e) < d(a, b) + d(c, e)) reverse(o.begin() + i, o.begin() + j + 1);
    }
    double len = 0;
    rep(i, n) len += d(o[i], o[(i + 1) % n]);
    rep(i, n) cout << o[i] << lf;
    cerr << "iter = " << iter << lf;
    cerr << "Score = " << llround(1e6 * n / len) << lf;
}
