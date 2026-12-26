#include "base.h"
#include "beam/beam.h"

const ll P = 998244353;
const ll N = 9, M = 20, G = 7;
ll st[M][9];
ll cap[4] = {1, 3, 3, 4};
ll topr = 30;
vector<vector<int>> cid;
vector<array<ll, 9>> cs;
vll cen;
vll fo[4] = {{0}, {0, 1, 2}, {0, 3, 6}, {0, 1, 2, 3, 4, 5, 6, 7, 8}};

ll kind(ll p, ll q) { return (q == G - 1) + 2 * (p == G - 1); }

struct St {
    ll b[N * N];
    ll t = 0, sc = 0;
    ll gain(int c, ll p, ll q) const {
        ll g = 0;
        for (ll o : fo[kind(p, q)]) {
            ll x = b[(p + o / 3) * N + q + o % 3] + cs[c][o];
            g += x >= P ? x - P : x;
        }
        return g;
    }
    void apply(const int& c) {
        ll p = t / G, q = t % G;
        sc += gain(c, p, q);
        rep(i, 3) rep(j, 3) {
            ll& x = b[(p + i) * N + q + j];
            x += cs[c][i * 3 + j];
            if (x >= P) x -= P;
        }
        t++;
    }
    template <class F>
    void cands(F f) {
        static vector<pair<double, int>> v;
        v.clear();
        ll p = t / G, q = t % G;
        ll ce = cen[cap[kind(p, q)]];
        rep(c, ce) v.push_back({sc + gain(c, p, q), (int)c});
        if ((ll)v.size() > topr) {
            nth_element(v.begin(), v.begin() + topr, v.end(), greater<>());
            v.resize(topr);
        }
        for (auto& x : v) f(x.se, x.fi, 0);
    }
};

int main(int argc, char** argv) {
    ll n, m, k, w = 300;
    if (argc > 1) w = atoll(argv[1]);
    cin >> n >> m >> k;
    St s0;
    rep(i, N * N) cin >> s0.b[i];
    rep(s, M) rep(i, 9) cin >> st[s][i];
    ll lmax = 4;
    vector<int> cu;
    cen.assign(lmax + 1, 0);
    rep(len, lmax + 1) {
        cu.assign(len, 0);
        while (1) {
            array<ll, 9> x{};
            for (int s : cu) rep(i, 9) x[i] = (x[i] + st[s][i]) % P;
            cid.push_back(cu);
            cs.push_back(x);
            ll i = len - 1;
            while (i >= 0 && cu[i] == M - 1) i--;
            if (i < 0) break;
            cu[i]++;
            rep(j, i + 1, len) cu[j] = cu[i];
        }
        cen[len] = cid.size();
    }
    Beam<St, int> bm;
    bm.dedup = false;
    vector<int> pa = bm.run(s0, G * G, w);
    vector<array<ll, 3>> ans;
    rep(t, pa.size()) for (int s : cid[pa[t]]) ans.push_back({s, t / G, t % G});
    clf(ans.size());
    for (auto& x : ans) cout << x[0] << " " << x[1] << " " << x[2] << lf;
    cerr << "used = " << ans.size() << " ms = " << timer.ms() << lf;
    return 0;
}
