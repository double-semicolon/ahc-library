#include "base.h"
#include "pattern/chokudai_search_0.inc"

void gen(ull seed) {
    rng.seed(seed * 2654435761ULL + 12345);
    rep(i, 20) rng.next();
    rep(i, GN) rep(j, GN) gv[i][j] = rng.rnd(1, 100);
}

ll replay(const vector<Act>& p, bool greedy) {
    State s;
    s.init(GN / 2, GN / 2);
    for (auto& a : p) {
        int nr = s.r + DR[a.d], nc = s.c + DC[a.d];
        assert(0 <= nr && nr < GN && 0 <= nc && nc < GN);
        assert(a.g == (s.used[nr * GN + nc] ? 0 : gv[nr][nc]));
        if (greedy) {
            int m = 0;
            s.cands([&](const Act& b, double e) { m = max(m, b.g); });
            assert(a.g == m);
        }
        s.apply(a);
    }
    return s.sc;
}

int main() {
    ll T = 60;
    rep(cs, 8) {
        gen(cs + 1);
        State s;
        s.init(GN / 2, GN / 2);
        ll prev = -1;
        for (ll lp : {1, 2, 5, 20}) {
            auto p = solve(s, T, 1e18, lp, 1);
            assert((ll)p.size() == T);
            ll sc = replay(p, lp == 1);
            assert(sc >= prev);
            prev = sc;
        }
        auto p3 = solve(s, T, 1e18, 5, 3);
        assert((ll)p3.size() == T);
        replay(p3, false);
        auto p0 = solve(s, T, -1, 1000000, 1);
        assert((ll)p0.size() == T);
        replay(p0, true);
        double t0 = timer.ms();
        auto pt = solve(s, T, t0 + 30, 1000000000, 1);
        assert((ll)pt.size() == T);
        assert(replay(pt, false) >= replay(p0, true));
        assert(timer.ms() - t0 < 3000);
    }
    {
        gen(100);
        State s;
        s.init(0, 0);
        ll T2 = 7;
        ll best = 0;
        rep(m, 1LL << (2 * T2)) {
            State z = s;
            bool ok = true;
            rep(i, T2) {
                int d = m >> (2 * i) & 3;
                int nr = z.r + DR[d], nc = z.c + DC[d];
                if (nr < 0 || nr >= GN || nc < 0 || nc >= GN) {
                    ok = false;
                    break;
                }
                z.apply(Act{d, z.used[nr * GN + nc] ? 0 : gv[nr][nc]});
            }
            if (ok) best = max(best, z.sc);
        }
        auto p = solve(s, T2, 1e18, 100000, 1);
        State z = s;
        for (auto& a : p) z.apply(a);
        assert(z.sc == best);
    }
    cout << "ok" << lf;
}
