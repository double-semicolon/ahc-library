#include "src/beam/beam_diff_0.inc"

int main() {
    rep(cs, 30) {
        ll n = 12;
        qa.assign(n, 0);
        rep(i, n) qa[i] = rng.rnd(1, 1000);
        qtg = rng.rnd(1, 6000);
        auto p = pick_sum_diff(1 << 13);
        assert((ll)p.size() == n);
        ll s = 0;
        rep(i, n) if (p[i]) s += qa[i];
        ll bs = INF;
        rep(b, 1 << n) {
            ll x = 0;
            rep(i, n) if (b >> i & 1) x += qa[i];
            chmin(bs, abs(qtg - x));
        }
        assert(abs(qtg - s) == bs);
        auto g = pick_sum_diff(3);
        assert((ll)g.size() == n);
    }
    cout << "ok" << lf;
}
