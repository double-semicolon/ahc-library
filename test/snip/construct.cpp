#include "base.h"
#include "pattern/construct_0.inc"
#include "pattern/construct_1.inc"

bool cover(const vpll& r, ll h, ll w, bool closed)
{
    if ((ll)r.size() != h * w) return false;
    set<pll> st(r.begin(), r.end());
    if ((ll)st.size() != h * w) return false;
    for (auto [i, j] : r)
        if (i < 0 || i >= h || j < 0 || j >= w) return false;
    ll m = r.size();
    rep(k, m - 1 + closed)
    {
        pll a = r[k], b = r[(k + 1) % m];
        if (abs(a.fi - b.fi) + abs(a.se - b.se) != 1) return false;
    }
    return true;
}

double tour(const vll& x, const vll& y, const vll& p)
{
    ll n = p.size();
    double s = 0;
    rep(i, n) s += hypot(x[p[i]] - x[p[(i + 1) % n]], y[p[i]] - y[p[(i + 1) % n]]);
    return s;
}

bool perm(vll p)
{
    sort(p.begin(), p.end());
    rep(i, p.size()) if (p[i] != i) return false;
    return true;
}

vll nearest(const vll& x, const vll& y)
{
    ll n = x.size();
    vll p = {0};
    vb used(n, false);
    used[0] = true;
    rep(k, n - 1)
    {
        ll c = p.back(), b = -1;
        double bd = 1e18;
        rep(i, n)
        {
            if (used[i]) continue;
            double d = hypot(x[c] - x[i], y[c] - y[i]);
            if (d < bd) bd = d, b = i;
        }
        used[b] = true;
        p.pub(b);
    }
    return p;
}

int main(int argc, char** argv)
{
    rng.seed(1225);
    rep(h, 1, 10) rep(w, 1, 10)
    {
        if (!cover(snake(h, w), h, w, false)) return cout << "NG snake " << h << " " << w << endl, 1;
        if (!cover(spiral(h, w), h, w, false)) return cout << "NG spiral " << h << " " << w << endl, 1;
        if (spiral(h, w)[0] != pll{0, 0}) return cout << "NG spiral start" << endl, 1;
        vpll c = cycle(h, w);
        bool can = h >= 2 && w >= 2 && (h % 2 == 0 || w % 2 == 0);
        if (can && (!cover(c, h, w, true) || c[0] != pll{0, 0})) return cout << "NG cycle " << h << " " << w << endl, 1;
        if (!can && !c.empty()) return cout << "NG cycle empty " << h << " " << w << endl, 1;
    }
    rep(k, 1, 6)
    {
        ll n = 1LL << k;
        vpll at(n * n, {-1, -1});
        rep(x, n) rep(y, n)
        {
            ll d = hilbert(x, y, k);
            if (d < 0 || d >= n * n || at[d].fi != -1) return cout << "NG hilbert range " << k << endl, 1;
            at[d] = {x, y};
        }
        rep(d, n * n - 1) if (abs(at[d].fi - at[d + 1].fi) + abs(at[d].se - at[d + 1].se) != 1) return cout << "NG hilbert adj " << k << endl, 1;
    }
    rep(it, 200)
    {
        ll h = rng.rnd(1, 9), w = rng.rnd(1, 9);
        vs g(h, string(w, '.'));
        rep(i, h) rep(j, w) if (rng.rnd(100) < 25) g[i][j] = '#';
        ll si = rng.rnd(h), sj = rng.rnd(w);
        g[si][sj] = '.';
        vvll ds = makev<ll>(h, w, -1LL);
        queue<pll> q;
        ds[si][sj] = 0;
        q.push({si, sj});
        ll cnt = 0;
        const ll ai[4] = {-1, 1, 0, 0}, aj[4] = {0, 0, -1, 1};
        while (!q.empty())
        {
            auto [i, j] = q.front();
            q.pop();
            cnt++;
            rep(d, 4)
            {
                ll ni = i + ai[d], nj = j + aj[d];
                if (ni < 0 || ni >= h || nj < 0 || nj >= w || g[ni][nj] == '#' || ds[ni][nj] >= 0) continue;
                ds[ni][nj] = ds[i][j] + 1;
                q.push({ni, nj});
            }
        }
        string ops = walk_all(g, si, sj);
        if ((ll)ops.size() != 2 * (cnt - 1)) return cout << "NG walk len" << endl, 1;
        set<pll> vis;
        ll ci = si, cj = sj;
        vis.insert({ci, cj});
        for (char c : ops)
        {
            ll d = string("UDLR").find(c);
            ci += ai[d], cj += aj[d];
            if (ci < 0 || ci >= h || cj < 0 || cj >= w || g[ci][cj] == '#') return cout << "NG walk wall" << endl, 1;
            vis.insert({ci, cj});
        }
        if ((ll)vis.size() != cnt || ci != si || cj != sj) return cout << "NG walk cover" << endl, 1;
    }
    rng.seed(1225);
    ll tc = argc > 1 ? 10 : 3, n = argc > 1 ? 1000 : 300, len = 10000;
    double s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    ll bw = len / sqrt(n / 2.0);
    rep(t, tc)
    {
        vll x(n), y(n), id(n);
        rep(i, n) x[i] = rng.rnd(len), y[i] = rng.rnd(len);
        iota(id.begin(), id.end(), 0);
        vll a = strip_order(x, y, bw), b = hilbert_order(x, y, 14), c = nearest(x, y);
        if (!perm(a) || !perm(b)) return cout << "NG perm" << endl, 1;
        rep(i, n - 1) if (x[a[i]] / bw > x[a[i + 1]] / bw) return cout << "NG strip" << endl, 1;
        s0 += tour(x, y, id), s1 += tour(x, y, a), s2 += tour(x, y, b), s3 += tour(x, y, c);
    }
    if (argc > 1) cout << fixed << setprecision(0) << "bw " << bw << " order " << s0 / tc << " strip " << s1 / tc << " hilbert " << s2 / tc << " nn " << s3 / tc << lf;
    if (s1 > s0 * 0.2 || s2 > s0 * 0.2) return cout << "NG long " << s0 << " " << s1 << " " << s2 << endl, 1;
    cout << "ok" << endl;
    return 0;
}
