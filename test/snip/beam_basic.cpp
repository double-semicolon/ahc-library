#include "pattern/beam_basic_0.inc"

int main() {
    rep(i, GN) rep(j, GN) gv[i][j] = rng.rnd(1, 100), zb[i][j] = rng.next(), zp[i][j] = rng.next();
    ll pre = -1;
    for (ll w : {1, 10, 100}) {
        auto p = solve(100, w);
        assert(p.size() == 100);
        State s;
        s.init(GN / 2, GN / 2);
        for (auto& a : p) {
            int nr = s.r + DR[a.d], nc = s.c + DC[a.d];
            assert(0 <= nr && nr < GN && 0 <= nc && nc < GN);
            assert(a.g == s.b[nr][nc]);
            s.apply(a);
        }
        assert(s.sc > 0);
        if (w == 100) assert(s.sc > pre);
        if (w == 1) pre = s.sc;
    }
    cout << "ok" << lf;
}
