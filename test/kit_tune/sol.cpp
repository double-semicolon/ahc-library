// kit/tune.py・kit/vis.html の確認用の題材：巡回路の 2-opt 焼きなまし（引数なしで実行すると自己テスト）
#include "base.h"
#include "../../kit/vis.h"

struct P
{
    ll n;
    vector<double> x, y;
    vector<int> ord, pos;
    vector<vector<int>> nb;
    double d(ll a, ll b) const { return hypot(x[a] - x[b], y[a] - y[b]); }
    double len() const
    {
        double s = 0;
        rep(i, n) s += d(ord[i], ord[(i + 1) % n]);
        return s;
    }
    void init(ll k)
    {
        ord.resize(n);
        pos.resize(n);
        rep(i, n) ord[i] = pos[i] = i;
        nb.assign(n, {});
        rep(i, n)
        {
            vector<pair<double, int>> v;
            rep(j, n) if (j != i) v.pub({d(i, j), (int)j});
            sort(all(v));
            rep(j, min<ll>(k, n - 1)) nb[i].pub(v[j].se);
        }
    }
    void draw(const string &cap)
    {
        rep(i, n) vis.line(x[ord[i]], y[ord[i]], x[ord[(i + 1) % n]], y[ord[(i + 1) % n]], "steelblue");
        vis.frame(cap);
    }
    double run(ll it, double t0, double t1, bool tr)
    {
        double cur = len(), best = cur;
        rep(i, n) vis.circle(x[i], y[i], 4, "black");
        vis.keep();
        draw("start");
        rep(k, it)
        {
            if (k % max<ll>(1, it / 200) == 0)
            {
                if (tr)
                    cerr << "plot " << k << " " << cur << " cur" << lf << "plot " << k << " " << best << " best" << lf;
                vis.plot(k, cur, "cur");
            }
            if (k % max<ll>(1, it / 20) == 0)
                draw("iter " + to_string(k) + " len " + to_string((ll)cur));
            double t = t0 * pow(t1 / t0, (double)k / it);
            ll a = rng.rnd(n), c = nb[a][rng.rnd(nb[a].size())];
            ll i = pos[a], j = pos[c];
            ll b = ord[(i + 1) % n], e = ord[(j + 1) % n];
            if (b == c || e == a)
                continue;
            double dl = d(a, c) + d(b, e) - d(a, b) - d(c, e);
            if (dl <= 0 || rng.rnd01() < exp(-dl / t))
            {
                ll l = min(i, j) + 1, r = max(i, j);
                while (l < r)
                {
                    swap(ord[l], ord[r]);
                    pos[ord[l]] = l;
                    pos[ord[r]] = r;
                    l++;
                    r--;
                }
                cur += dl;
                chmin(best, cur);
            }
        }
        draw("end len " + to_string((ll)cur));
        return cur;
    }
};

double env(const char *s, double v) { return getenv(s) ? atof(getenv(s)) : v; }

int main(int argc, char **argv)
{
    P p;
    if (argc == 1)
    {
        p.n = 100;
        p.x.resize(p.n);
        p.y.resize(p.n);
        rep(i, p.n) p.x[i] = rng.rnd(1000), p.y[i] = rng.rnd(1000);
        p.init(8);
        double s0 = p.len();
        double s1 = p.run(20000, 30, 1, false);
        assert(abs(s1 - p.len()) < 1e-6);
        assert(s1 < s0 * 0.5);
        vll c(p.n);
        rep(i, p.n) c[p.ord[i]]++, assert(p.pos[p.ord[i]] == i);
        rep(i, p.n) assert(c[i] == 1);
        cout << "ok" << lf;
        return 0;
    }
    cin >> p.n;
    p.x.resize(p.n);
    p.y.resize(p.n);
    rep(i, p.n) cin >> p.x[i] >> p.y[i];
    double t0 = env("T0", 300), t1 = env("T1", 30);
    ll k = (ll)env("K", 30), it = (ll)env("IT", 100000);
    if (argc >= 5)
        t0 = atof(argv[2]), t1 = atof(argv[3]), k = atoll(argv[4]);
    p.init(k);
    double s = p.run(it, t0, t1, getenv("TRACE") != nullptr);
    rep(i, p.n) cout << p.ord[i] << lf;
    cerr << "Score = " << (ll)round(s) << lf;
    return 0;
}
