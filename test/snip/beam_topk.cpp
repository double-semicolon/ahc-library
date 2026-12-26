#include "src/beam/beam_1.inc"

ll total(const vector<int>& p) {
    vll b(tb0, tb0 + TL + 2);
    rep(t, TL) rep(k, 3) b[t + k] = (b[t + k] + tsv[p[t]][k]) % TP;
    ll s = 0;
    for (ll x : b) s += x;
    return s;
}

int main() {
    rep(cs, 3) {
        rep(i, TL + 2) tb0[i] = rng.rnd(TP);
        rep(m, TM) rep(k, 3) tsv[m][k] = rng.rnd(TP);
        for (ll w : {1, 5, 20}) {
            topr = TM;
            auto p = stamp_line(w);
            topr = w;
            auto q = stamp_line(w);
            assert((ll)p.size() == TL && p == q);
            topr = 3;
            auto r = stamp_line(w);
            assert((ll)r.size() == TL);
            if (w <= 3) assert(r == p);
            assert(total(p) > (ll)TL * (TP / 10 * 9));
        }
    }
    topr = 30;
    cout << "ok" << lf;
}
