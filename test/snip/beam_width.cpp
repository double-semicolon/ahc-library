#include "pattern/beam_width_0.inc"
#include "pattern/beam_width_1.inc"

void gen(ull seed) {
    rng.seed(seed * 2654435761ULL + 12345);
    rep(i, 20) rng.next();
    rep(i, GN) rep(j, GN) gv[i][j] = rng.rnd(1, 100), zb[i][j] = rng.next(), zp[i][j] = rng.next();
}

ll replay(const vector<Act>& p) {
    State s;
    s.init(GN / 2, GN / 2);
    for (auto& a : p) {
        int nr = s.r + DR[a.d], nc = s.c + DC[a.d];
        assert(0 <= nr && nr < GN && 0 <= nc && nc < GN);
        assert(a.g == s.b[nr][nc]);
        s.apply(a);
    }
    return s.sc;
}

bool same(const vector<Act>& x, const vector<Act>& y) {
    if (x.size() != y.size()) return false;
    rep(i, x.size()) {
        if (x[i].d != y[i].d || x[i].g != y[i].g) return false;
    }
    return true;
}

int main() {
    ll T = 80;
    rep(cs, 6) {
        gen(cs + 1);
        State s;
        s.init(GN / 2, GN / 2);
        Beam<State, Act> b1;
        auto g = b1.run(s, T, 1);
        ll gs = replay(g);
        auto p1 = solve(s, T, 1e18, 1, 1);
        assert(same(p1, g));
        auto p2 = solve(s, T, 1e18, 4, 64);
        Beam<State, Act> b2;
        b2.init(s);
        ll w = 4;
        rep(t, T) {
            assert(b2.step(w));
            w = min(64LL, w * 2);
        }
        assert(same(p2, b2.path(b2.best())));
        assert((ll)p2.size() == T);
        auto p3 = solve(s, T, -1e18, 8, 1000);
        Beam<State, Act> b3;
        assert(same(p3, b3.run(s, T, 8)));
        double t0 = timer.ms();
        auto p4 = solve(s, T, t0 + 100, 20, 100000);
        double el = timer.ms() - t0;
        assert((ll)p4.size() == T);
        assert(replay(p4) > gs);
        assert(el < 5000);
    }
    {
        gen(7);
        State s;
        s.init(GN / 2, GN / 2);
        vector<double> wt(60);
        rep(i, 60) wt[i] = (i % 7 == 6 ? 5 : 1);
        auto p = run_wt<State, Act>(s, 60, timer.ms() + 30, wt, 5, 200);
        assert(p.size() == 60);
        assert(replay(p) > 0);
        vector<double> one(60, 1);
        auto q = run_wt<State, Act>(s, 60, timer.ms() - 1, one, 3, 3);
        Beam<State, Act> bm;
        assert(same(q, bm.run(s, 60, 3)));
    }
    cout << "ok" << lf;
}
