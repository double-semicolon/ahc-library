#include "base.h"

struct PD
{
    ll m, k, dep, cur = 0, iters = 0;
    vll px, py, path, use;
    PD(ll m_, ll k_) : m(m_), k(k_), dep(2 * m_), px(2 * m_ + 1), py(2 * m_ + 1), use(m_) {}
    ll dist(ll a, ll b) const { return abs(px[a] - px[b]) + abs(py[a] - py[b]); }
    ll len(const vll &q) const
    {
        ll s = 0;
        rep(i, q.size() - 1) s += dist(q[i], q[i + 1]);
        return s;
    }
    array<ll, 3> best_ins(const vll &q, ll o) const
    {
        ll a = 2 * o, b = 2 * o + 1, n = q.size(), ba = INF, bi = 0;
        array<ll, 3> r = {INF, 0, 0};
        rep(g, n - 1)
        {
            ll u = q[g], v = q[g + 1], w = dist(u, v);
            ll cb = dist(u, b) + dist(b, v) - w;
            if (g > 0 && ba + cb < r[0])
                r = {ba + cb, bi, g};
            ll same = dist(u, a) + dist(a, b) + dist(b, v) - w;
            if (same < r[0])
                r = {same, g, g};
            ll ca = dist(u, a) + dist(a, v) - w;
            if (ca < ba)
                ba = ca, bi = g;
        }
        return r;
    }
    vll put(const vll &q, ll o, ll gi, ll gj) const
    {
        vll r;
        r.reserve(q.size() + 2);
        rep(i, q.size())
        {
            r.pub(q[i]);
            if (i == gi)
                r.pub(2 * o);
            if (i == gj)
                r.pub(2 * o + 1);
        }
        return r;
    }
    vll cut(const vll &q, ll o) const
    {
        vll r;
        r.reserve(q.size());
        for (ll v : q)
            if (v / 2 != o)
                r.pub(v);
        return r;
    }
    void init()
    {
        path = {dep, dep};
        fill(use.begin(), use.end(), 0);
        rep(c, k)
        {
            array<ll, 3> b = {INF, 0, 0};
            ll bo = -1;
            rep(o, m)
            {
                if (use[o])
                    continue;
                auto r = best_ins(path, o);
                if (r[0] < b[0])
                    b = r, bo = o;
            }
            path = put(path, bo, b[1], b[2]);
            use[bo] = 1;
        }
        cur = len(path);
    }
    void sa(double until, double t0, double t1)
    {
        double st = timer.ms(), temp = t0;
        vll bp = path, bu = use;
        ll bl = cur, n = path.size();
        if (k == 0)
            return;
        for (ll it = 0;; it++)
        {
            if ((it & 127) == 0)
            {
                double now = timer.ms();
                if (now >= until)
                    break;
                temp = t0 * pow(t1 / t0, (now - st) / (until - st));
            }
            iters++;
            double lim = -temp * log(rng.rnd01());
            ll i = 1 + rng.rnd(n - 2), v = path[i], o = v / 2;
            if (k < m && rng.rnd(2) == 0)
            {
                ll o2 = rng.rnd(m);
                if (use[o2])
                    continue;
                vll q = cut(path, o);
                auto r = best_ins(q, o2);
                ll nl = len(q) + r[0];
                if (nl - cur > lim)
                    continue;
                path = put(q, o2, r[1], r[2]);
                use[o] = 0, use[o2] = 1, cur = nl;
            }
            else
            {
                ll j = find(path.begin(), path.end(), v ^ 1) - path.begin();
                ll lo = v % 2 == 0 ? 1 : j + 1, hi = v % 2 == 0 ? j - 1 : n - 2;
                ll t = lo + rng.rnd(hi - lo + 1);
                if (t == i)
                    continue;
                ll a = t > i ? path[t] : path[t - 1], b = t > i ? path[t + 1] : path[t];
                ll d = dist(path[i - 1], path[i + 1]) - dist(path[i - 1], v) - dist(v, path[i + 1]);
                d += dist(a, v) + dist(v, b) - dist(a, b);
                if (d > lim)
                    continue;
                if (t > i)
                    rotate(path.begin() + i, path.begin() + i + 1, path.begin() + t + 1);
                else
                    rotate(path.begin() + t, path.begin() + i, path.begin() + i + 1);
                cur += d;
            }
            if (cur < bl)
                bl = cur, bp = path, bu = use;
        }
        path = bp, use = bu, cur = bl;
    }
};

int main()
{
    ll M = 1000, k = 50, C = 400;
    vll a(M), b(M), c(M), d(M), key(M), id(M);
    rep(i, M)
    {
        cin >> a[i] >> b[i] >> c[i] >> d[i];
        key[i] = max({abs(a[i] - 400), abs(b[i] - 400), abs(c[i] - 400), abs(d[i] - 400)});
    }
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](ll x, ll y) { return key[x] < key[y]; });
    PD s(C, k);
    rep(o, C)
    {
        ll i = id[o];
        s.px[2 * o] = a[i], s.py[2 * o] = b[i], s.px[2 * o + 1] = c[i], s.py[2 * o + 1] = d[i];
    }
    s.px[s.dep] = 400, s.py[s.dep] = 400;
    s.init();
    ll g = s.cur;
    s.sa(1800, 45, 4);
    cout << k;
    rep(o, C) if (s.use[o]) cout << " " << id[o] + 1;
    cout << lf << s.path.size();
    for (ll v : s.path) cout << " " << s.px[v] << " " << s.py[v];
    cout << lf;
    cerr << "greedy = " << g << " len = " << s.cur << " iter = " << s.iters << lf;
    return 0;
}
