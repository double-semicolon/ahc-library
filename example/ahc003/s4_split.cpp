#include "base.h"
#include "prob/linreg.h"

const ll N = 30, Q = 1000;

struct Judge
{
    bool loc = false;
    ll k = 0;
    ll th[N][N], tv[N][N];
    vector<array<ll, 4>> qs;
    vll ta;
    vector<double> te;
    double sc = 0;
    void init()
    {
#ifdef LOCAL
        loc = true;
        rep(i, N) rep(j, N - 1) cin >> th[i][j];
        rep(i, N - 1) rep(j, N) cin >> tv[i][j];
        qs.resize(Q);
        ta.resize(Q);
        te.resize(Q);
        rep(q, Q)
        {
            rep(d, 4) cin >> qs[q][d];
            cin >> ta[q] >> te[q];
        }
#endif
    }
    array<ll, 4> next()
    {
        if (loc) return qs[k];
        array<ll, 4> r;
        rep(d, 4) cin >> r[d];
        return r;
    }
    ll ask(const string &p)
    {
        cout << p << endl;
        ll r;
        if (loc)
        {
            ll i = qs[k][0], j = qs[k][1], b = 0;
            for (char c : p)
            {
                if (c == 'U') b += tv[--i][j];
                if (c == 'D') b += tv[i++][j];
                if (c == 'L') b += th[i][--j];
                if (c == 'R') b += th[i][j++];
            }
            assert(i == qs[k][2] && j == qs[k][3]);
            r = llround(b * te[k]);
            sc += pow(0.998, Q - 1 - k) * ta[k] / b;
        }
        else
            cin >> r;
        k++;
        return r;
    }
    void fin(const vector<double> &w)
    {
        if (!loc) return;
        double er = 0;
        rep(i, N) rep(j, N - 1) er += abs(w[i * (N - 1) + j] - th[i][j]);
        rep(i, N - 1) rep(j, N) er += abs(w[N * (N - 1) + i * N + j] - tv[i][j]);
        cerr << "err = " << er / (N * (N - 1) * 2) << endl;
        cerr << "ms = " << timer.ms() << endl;
        cerr << "Score = " << llround(2312311 * sc) << endl;
    }
};

const ll E = N * (N - 1) * 2;
ll eh(ll i, ll j) { return i * (N - 1) + j; }
ll ev(ll i, ll j) { return N * (N - 1) + i * N + j; }

struct Path
{
    string p;
    vll es;
};

Path route(const vector<double> &w, ll si, ll sj, ll ti, ll tj)
{
    static double ds[N * N];
    static ll pv[N * N];
    const ll di[4] = {-1, 1, 0, 0}, dj[4] = {0, 0, -1, 1};
    const char dc[] = "UDLR";
    fill(ds, ds + N * N, 1e18);
    priority_queue<pair<double, ll>, vector<pair<double, ll>>, greater<>> pq;
    ds[ti * N + tj] = 0;
    pq.push({0, ti * N + tj});
    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > ds[u]) continue;
        if (u == si * N + sj) break;
        ll i = u / N, j = u % N;
        rep(k, 4)
        {
            ll a = i + di[k], b = j + dj[k];
            if (a < 0 || a >= N || b < 0 || b >= N) continue;
            ll e = k == 0 ? ev(a, j) : k == 1 ? ev(i, j) : k == 2 ? eh(i, b) : eh(i, j);
            if (chmin(ds[a * N + b], d + w[e]))
            {
                pv[a * N + b] = k;
                pq.push({d + w[e], a * N + b});
            }
        }
    }
    Path r;
    ll i = si, j = sj;
    while (i != ti || j != tj)
    {
        ll k = pv[i * N + j] ^ 1;
        ll a = i + di[k], b = j + dj[k];
        r.es.pub(k == 0 ? ev(a, j) : k == 1 ? ev(i, j) : k == 2 ? eh(i, b) : eh(i, j));
        r.p += dc[k];
        i = a, j = b;
    }
    return r;
}

int main()
{
    Judge jd;
    jd.init();
    const ll S = 2, P = 2 * N * S, SE = 3, VE = 30;
    const double PS = 2000, DV = 3e5, RATE = 0.3, C = 1.0, TIE = 1e-7;
    vll pid(E);
    rep(i, N) rep(j, N - 1) pid[eh(i, j)] = i * S + j * S / (N - 1);
    rep(i, N - 1) rep(j, N) pid[ev(i, j)] = N * S + j * S + i * S / (N - 1);
    LinReg lr(P);
    rep(a, 2 * N) lr.add_sp({{a * S, 1.0}, {a * S + 1, -1.0}}, 0, TIE);
    double lam = 1 / (PS * PS);
    vector<double> x(P, 5000), sd(P, PS), res(E, 0), w(E, 5000), wo(E);
    rep(q, Q)
    {
        auto [si, sj, ti, tj] = jd.next();
        double c = C * (1 - (double)q / Q);
        rep(e, E)
        {
            w[e] = clamp(x[pid[e]] + res[e], 1000.0, 9000.0);
            wo[e] = max(w[e] - c * sd[pid[e]], 500.0);
        }
        Path r = route(wo, si, sj, ti, tj);
        double y = jd.ask(r.p), s = 0;
        vector<double> ob(P, 0);
        for (ll e : r.es)
        {
            s += w[e];
            ob[pid[e]] += 1;
        }
        double sg = 0.058 * y;
        lr.add(ob, y, 1 / (sg * sg + DV * r.es.size()));
        bool ok = timer.ms() < 1800;
        if (ok && q % SE == 0) x = lr.solve(lam, vector<double>(P, 5000));
        if (ok && q % VE == 0)
        {
            vector<double> v = lr.var(lam);
            rep(p, P) sd[p] = sqrt(v[p]);
        }
        double d = (y - s) / r.es.size() * RATE;
        for (ll e : r.es) res[e] = clamp(res[e] + d, -2000.0, 2000.0);
    }
    jd.fin(w);
    return 0;
}
