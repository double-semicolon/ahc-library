#include "beam/beam.h"
#include "beam/beam_diff.h"

int n, m;
ull z1[12][12], z2[12][12];
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

struct Act {
    int d;
    ll g;
};

struct St {
    ll b[12][12];
    int r, c;
    ll sc;
    ull hv;
    void apply(const Act& a) {
        r += DR[a.d], c += DC[a.d];
        sc += a.g;
        if (a.g) b[r][c] = 0, hv ^= z1[r][c];
    }
    void undo(const Act& a) {
        if (a.g) b[r][c] = a.g, hv ^= z1[r][c];
        sc -= a.g;
        r -= DR[a.d], c -= DC[a.d];
    }
    template <class F>
    void cands(F f) {
        rep(d, 4) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            ll g = b[nr][nc];
            f(Act{(int)d, g}, sc + g, hv ^ (g ? z1[nr][nc] : 0) ^ z2[nr][nc]);
        }
    }
};

ll play(St x, const vector<Act>& p) {
    for (auto& a : p) {
        int nr = x.r + DR[a.d], nc = x.c + DC[a.d];
        assert(0 <= nr && nr < n && 0 <= nc && nc < m && a.g == x.b[nr][nc]);
        x.apply(a);
    }
    return x.sc;
}

int main() {
    rep(cs, 60) {
        n = rng.rnd(1, 13), m = rng.rnd(2, 13);
        ll t = rng.rnd(1, 60), w = rng.rnd(1, 40);
        if (cs % 5 == 0) w = rng.rnd(1, 4);
        St s{};
        rep(i, n) rep(j, m) z1[i][j] = rng.next(), z2[i][j] = rng.next(), s.b[i][j] = rng.rnd(0, 30);
        s.r = rng.rnd(n), s.c = rng.rnd(m);
        s.b[s.r][s.c] = 0;
        rep(dd, 2) {
            Beam<St, Act> a;
            a.dedup = dd;
            auto p = a.run(s, t, w);
            St u = s;
            BeamDiff<St, Act> b;
            b.dedup = dd;
            b.init(u);
            rep(i, t) {
                assert(b.step(w));
                St x = s;
                for (auto& q : b.fix) x.apply(q);
                assert(x.r == u.r && x.c == u.c && x.sc == u.sc && x.hv == u.hv);
                rep(i2, n) rep(j2, m) assert(x.b[i2][j2] == u.b[i2][j2]);
            }
            auto q = b.path(b.best());
            assert((ll)p.size() == t && (ll)q.size() == t);
            ll x = play(s, p), y = play(s, q);
            if (dd) assert(x == y);
            assert(a.size() == b.size());
            if (dd) {
                vector<double> e1 = a.ev, e2 = b.ev;
                sort(e1.begin(), e1.end());
                sort(e2.begin(), e2.end());
                assert(e1 == e2);
                rep(i, b.size()) assert(play(s, b.path(i)) == (ll)b.ev[i]);
            }
        }
    }
    cout << "ok" << lf;
}
