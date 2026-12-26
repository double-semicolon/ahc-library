#include "pattern/beam_hash_0.inc"

int main() {
    ll a = 0, b = 0;
    rep(cs, 5) {
        rep(k, CK) rep(i, CM) cv[k][i] = rng.rnd(-9, 10);
        rep(i, CM) ct[i] = 0;
        rep(j, CT) {
            ll k = rng.rnd(CK);
            rep(i, CM) ct[i] += cv[k][i];
        }
        rep(i, CM) ct[i] += rng.rnd(-3, 4);
        rep(dd, 2) {
            auto p = solve(50, dd);
            assert((ll)p.size() == CT);
            CS z{};
            for (int k : p) {
                assert(0 <= k && k < CK);
                z.apply(k);
            }
            ll e = 0;
            rep(i, CM) e += abs(z.x[i] - ct[i]);
            (dd ? a : b) += e;
        }
    }
    assert(a < b);
    cout << "ok" << lf;
}
