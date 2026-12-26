#include "beam/beam.h"

int n, m;
ll v[6][6];
ull z1[6][6], z2[6][6];
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

struct Act {
    int d;
    ll g;
};

struct St {
    ll b[6][6];
    int r, c;
    ll sc;
    ull hv;
    void apply(const Act& a) {
        r += DR[a.d], c += DC[a.d];
        sc += a.g;
        if (a.g) b[r][c] = 0, hv ^= z1[r][c];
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

ll bf(St& s, ll t) {
    if (t == 0) return s.sc;
    ll res = 0;
    rep(d, 4) {
        int nr = s.r + DR[d], nc = s.c + DC[d];
        if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
        St x = s;
        x.apply(Act{(int)d, s.b[nr][nc]});
        chmax(res, bf(x, t - 1));
    }
    return res;
}

int main() {
    rep(cs, 40) {
        n = rng.rnd(1, 6), m = rng.rnd(2, 6);
        ll t = rng.rnd(1, 9);
        St s{};
        rep(i, n) rep(j, m) v[i][j] = rng.rnd(0, 20), z1[i][j] = rng.next(), z2[i][j] = rng.next(), s.b[i][j] = v[i][j];
        s.r = rng.rnd(n), s.c = rng.rnd(m);
        s.b[s.r][s.c] = 0;
        ll want = bf(s, t);
        rep(dd, 2) {
            Beam<St, Act> bm;
            bm.dedup = dd;
            auto p = bm.run(s, t, 1 << 18);
            assert((ll)p.size() == t);
            St x = s;
            for (auto& a : p) {
                int nr = x.r + DR[a.d], nc = x.c + DC[a.d];
                assert(0 <= nr && nr < n && 0 <= nc && nc < m && a.g == x.b[nr][nc]);
                x.apply(a);
            }
            assert(x.sc == want);
            assert(bm.ev[bm.best()] == want);
        }
        Beam<St, Act> g;
        auto p = g.run(s, t, 1);
        assert((ll)p.size() == t && g.size() == 1);
        St x = s;
        for (auto& a : p) {
            ll mx = 0;
            x.cands([&](const Act& q, double e, ull) { chmax(mx, q.g); });
            assert(a.g == mx);
            x.apply(a);
        }
        Beam<St, Act> tl;
        auto q = tl.run_tl(s, t, timer.ms() + 5, 2, 50);
        assert((ll)q.size() == t);
    }
    cout << "ok" << lf;
}
