#include "src/beam/beam_0.inc"

int main() {
    rep(cs, 30) {
        ll n = 12;
        pa.assign(n, 0);
        rep(i, n) pa[i] = rng.rnd(1, 1000);
        ptg = rng.rnd(1, 6000);
        auto p = pick_sum(1 << 13);
        assert((ll)p.size() == n);
        ll s = 0;
        rep(i, n) if (p[i]) s += pa[i];
        ll bs = INF;
        rep(b, 1 << n) {
            ll x = 0;
            rep(i, n) if (b >> i & 1) x += pa[i];
            chmin(bs, abs(ptg - x));
        }
        assert(abs(ptg - s) == bs);
        auto g = pick_sum(1);
        assert((ll)g.size() == n);
    }
    cout << "ok" << lf;
}
