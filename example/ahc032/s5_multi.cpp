#include "base.h"
#include "beam/beam.h"

const ll P = 998244353;
const ll N = 9, M = 20, K = 81, G = 7;
ll st[M][9];
ll cap[4] = {2, 4, 4, 5};
double lam;
ll topr = 30;
vector<vector<int>> cid;
vector<array<ll, 9>> cs;
vll cen;
vector<int> ck[4];
vll fo[4] = {{0}, {0, 1, 2}, {0, 3, 6}, {0, 1, 2, 3, 4, 5, 6, 7, 8}};

ll kind(ll p, ll q) { return (q == G - 1) + 2 * (p == G - 1); }

struct St {
    ll b[N * N];
    ll t = 0, u = 0, sc = 0;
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
        u += cid[c].size();
        t++;
    }
    template <class F>
    void cands(F f) {
        static vector<pair<double, int>> v;
        v.clear();
        ll p = t / G, q = t % G, kd = kind(p, q);
        ll ce = cen[cap[kd]], nk = fo[kd].size();
        int bb[9];
        rep(i, nk) bb[i] = b[(p + fo[kd][i] / 3) * N + q + fo[kd][i] % 3];
        const int* tp = ck[kd].data();
        double th = -1e18;
        rep(c, ce) {
            ll nu = u + cid[c].size();
            if (nu > K) break;
            ll g = 0;
            rep(i, nk) {
                int x = bb[i] - P + tp[c * nk + i];
                g += x < 0 ? x + P : x;
            }
            double e = sc + g - lam * nu;
            if (e <= th) continue;
            v.push_back({e, (int)c});
            if ((ll)v.size() >= topr * 4) {
                nth_element(v.begin(), v.begin() + topr, v.end(), greater<>());
                v.resize(topr);
                th = v[0].fi;
                for (auto& x : v) chmin(th, x.fi);
            }
        }
        if ((ll)v.size() > topr) {
            nth_element(v.begin(), v.begin() + topr, v.end(), greater<>());
            v.resize(topr);
        }
        for (auto& x : v) f(x.se, x.fi, 0);
    }
};

int main(int argc, char** argv) {
    ll n, m, k, w = 150, nl = 7;
    double tl = 1500;
    if (argc > 1) w = atoll(argv[1]);
    if (argc > 2) tl = atof(argv[2]);
    if (argc > 3) nl = atoll(argv[3]);
    cin >> n >> m >> k;
    St s0;
    rep(i, N * N) cin >> s0.b[i];
    rep(s, M) rep(i, 9) cin >> st[s][i];
    ll lmax = 5;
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
    rep(kd, 4) rep(c, cen[cap[kd]]) for (ll o : fo[kd]) ck[kd].push_back(cs[c][o]);
    vector<double> ls = {0.03, 0.025, 0.035, 0.02, 0.04, 0.0275, 0.0325};
    ll bsc = -1, runs = 0;
    vector<int> bpa;
    double last = 0;
    for (double l : ls) {
        double t0 = timer.ms();
        if (runs >= nl || (runs > 0 && t0 + last * 1.5 > tl)) break;
        lam = l * P;
        Beam<St, int> bm;
        bm.dedup = false;
        bm.init(s0);
        rep(t, G * G) bm.step(w);
        ll bi = 0;
        rep(i, bm.size()) if (bm.cur[i].sc > bm.cur[bi].sc) bi = i;
        if (chmax(bsc, bm.cur[bi].sc)) bpa = bm.path(bi);
        last = timer.ms() - t0;
        runs++;
    }
    vector<array<ll, 3>> ans;
    rep(t, bpa.size()) for (int s : cid[bpa[t]]) ans.push_back({s, t / G, t % G});
    clf(ans.size());
    for (auto& x : ans) cout << x[0] << " " << x[1] << " " << x[2] << lf;
    cerr << "used = " << ans.size() << " runs = " << runs << " ms = " << timer.ms() << lf;
    return 0;
}
