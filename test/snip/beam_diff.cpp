#include "beam/beam.h"
#include "pattern/beam_diff_0.inc"

int main() {
    rep(i, GN) rep(j, GN) gv[i][j] = rng.rnd(1, 100), zb[i][j] = rng.next(), zp[i][j] = rng.next();
    for (ll w : {1, 7, 100}) {
        auto p = solve(120, w);
        assert(p.size() == 120);
        State s;
        s.init(GN / 2, GN / 2);
        State s0 = s;
        Beam<State, Act> bm;
        auto q = bm.run(s0, 120, w);
        assert(q.size() == p.size());
        ll x = 0, y = 0;
        for (auto& a : p) {
            int nr = s.r + DR[a.d], nc = s.c + DC[a.d];
            assert(0 <= nr && nr < GN && 0 <= nc && nc < GN);
            assert(a.g == s.b[nr][nc]);
            s.apply(a);
        }
        x = s.sc;
        for (auto& a : q) y += a.g;
        assert(x == y);
    }
    cout << "ok" << lf;
}
