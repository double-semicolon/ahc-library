#include "pattern/fix_order_0.inc"

ll total(const vector<int>& p) {
    vll b(fb0, fb0 + FL + 2);
    rep(t, FL) rep(k, 3) b[t + k] = (b[t + k] + fsv[p[t]][k]) % FP;
    ll s = 0;
    for (ll x : b) s += x;
    return s;
}

int main() {
    ll a = 0, c = 0;
    rep(cs, 20) {
        rep(i, FL + 2) fb0[i] = rng.rnd(FP);
        rep(m, FM) rep(k, 3) fsv[m][k] = rng.rnd(FP);
        rep(k, 3) fsv[FM][k] = 0;
        auto p = solve(1);
        assert((ll)p.size() == FL);
        FS s;
        rep(i, FL + 2) s.b[i] = fb0[i];
        for (int m : p) {
            assert(0 <= m && m <= FM);
            ll bm = 0;
            rep(x, FM + 1) chmax(bm, s.gain(x));
            assert(s.gain(m) == bm);
            s.apply(m);
        }
        assert(s.sc == total(p));
        auto q = solve(50);
        assert((ll)q.size() == FL);
        a += total(p), c += total(q);
    }
    assert(c > a);
    cout << "ok" << lf;
}
