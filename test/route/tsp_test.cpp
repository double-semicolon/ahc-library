#include "base.h"
#include "route/tsp.h"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
template <class T> T calc(const vector<vector<T>> &d, const vll &o, bool cyc)
{
    T s = 0;
    ll n = o.size();
    rep(i, n - 1) s += d[o[i]][o[i + 1]];
    if (cyc && n > 0)
        s += d[o[n - 1]][o[0]];
    return s;
}
template <class T> T brute(const vector<vector<T>> &d, bool cyc, bool fs, bool fe, ll s, ll e)
{
    ll n = d.size();
    vll o(n);
    iota(o.begin(), o.end(), 0);
    T best = 0;
    bool has = false;
    do
    {
        if ((cyc || fs) && o[0] != s)
            continue;
        if (!cyc && fe && o[n - 1] != e)
            continue;
        T c = calc(d, o, cyc);
        if (!has || c < best)
            best = c, has = true;
    } while (next_permutation(o.begin(), o.end()));
    return best;
}
template <class T> void chk(Tsp<T> &t, const vector<vector<T>> &d, bool cyc, bool fs, bool fe, ll s, ll e, const string &w)
{
    ll n = d.size();
    vll o = t.ord(), c = o;
    sort(c.begin(), c.end());
    rep(i, n) if (c[i] != i) fail(w + " perm");
    if ((cyc || fs) && o[0] != s)
        fail(w + " start");
    if (!cyc && fe && o[n - 1] != e)
        fail(w + " end");
    if (abs((double)(t.len() - calc(d, o, cyc))) > 1e-6)
        fail(w + " len");
}
template <class T> bool can2(const vector<vector<T>> &d, vll o, bool cyc, bool fs, bool fe)
{
    ll n = o.size();
    T base = calc(d, o, cyc);
    rep(l, n) rep(r, l + 1, n)
    {
        if ((cyc || fs) && l == 0)
            continue;
        if (!cyc && fe && r == n - 1)
            continue;
        vll x = o;
        reverse(x.begin() + l, x.begin() + r + 1);
        if ((double)(calc(d, x, cyc) - base) < -1e-7)
            return true;
    }
    return false;
}
template <class T> bool can3(const vector<vector<T>> &d, vll o, bool cyc, bool fs, bool fe)
{
    ll n = o.size();
    T base = calc(d, o, cyc);
    rep(l, n) rep(w, 1, 4)
    {
        ll r = l + w - 1;
        if (r >= n)
            break;
        if ((cyc || fs) && l == 0)
            continue;
        if (!cyc && fe && r == n - 1)
            continue;
        vll seg(o.begin() + l, o.begin() + r + 1), rest;
        rep(i, n) if (i < l || i > r) rest.push_back(o[i]);
        rep(k, (ll)rest.size() + 1) rep(f, 2)
        {
            if ((cyc || fs) && k == 0)
                continue;
            if (!cyc && fe && k == (ll)rest.size())
                continue;
            vll x = rest, sg = seg;
            if (f)
                reverse(sg.begin(), sg.end());
            x.insert(x.begin() + k, sg.begin(), sg.end());
            if ((double)(calc(d, x, cyc) - base) < -1e-7)
                return true;
        }
    }
    return false;
}
template <class T> void run(ll kind, ll &hit, ll &tot)
{
    rep(it, 40)
    {
        rng.seed(88172645463325252ULL + 1000003ULL * (kind + 1) + 7919ULL * it + sizeof(T));
        ll n = rng.rnd(1, 10);
        vector<vector<T>> d(n, vector<T>(n, 0));
        if (it % 2)
        {
            vll x(n), y(n);
            rep(i, n) x[i] = rng.rnd(100), y[i] = rng.rnd(100);
            rep(i, n) rep(j, n) d[i][j] = (T)(sizeof(T) == sizeof(double) && kind >= 0 && T(0.5) != T(0) ? hypot(x[i] - x[j], y[i] - y[j]) : round(hypot(x[i] - x[j], y[i] - y[j])));
        }
        else
            rep(i, n) rep(j, i) d[i][j] = d[j][i] = (T)rng.rnd(1, 50);
        bool cyc = kind == 0, fs = kind != 3, fe = kind == 2;
        ll s = rng.rnd(n), e = n >= 2 ? (s + 1 + rng.rnd(n - 1)) % n : s;
        if (kind == 2 && n < 2)
            continue;
        Tsp<T> t(d, cyc);
        t.fs = fs, t.fe = fe;
        t.nn(s, fe ? e : -1);
        chk(t, d, cyc, fs, fe, s, e, "nn");
        T a0 = t.len();
        T opt = brute(d, cyc, fs, fe, s, e);
        t.two_opt();
        chk(t, d, cyc, fs, fe, s, e, "2opt");
        if (can2(d, t.ord(), cyc, fs, fe))
            fail("2opt not local");
        t.or_opt();
        chk(t, d, cyc, fs, fe, s, e, "oropt");
        if (can3(d, t.ord(), cyc, fs, fe))
            fail("oropt not local");
        t.nn(s, fe ? e : -1);
        t.ls(true);
        chk(t, d, cyc, fs, fe, s, e, "ls");
        if ((double)(t.len() - a0) > 1e-7 || (double)(t.len() - opt) < -1e-7)
            fail("ls range");
        T a1 = t.len();
        t.sa(timer.ms() + 10);
        chk(t, d, cyc, fs, fe, s, e, "sa");
        if ((double)(t.len() - a1) > 1e-7 || (double)(t.len() - opt) < -1e-7)
            fail("sa range");
        tot++;
        if (abs((double)(t.len() - opt)) < 1e-7)
            hit++;
    }
}
void big()
{
    rep(tc, 300)
    {
        ll n = rng.rnd(4, 12);
        vector<double> x(n), y(n);
        rep(i, n)
        {
            ll j = rng.rnd(i + 1);
            if (i > 0 && rng.rnd(3) == 0)
                x[i] = x[j], y[i] = y[j];
            else
                x[i] = rng.rnd(0, 6) * 2e9, y[i] = rng.rnd(0, 6) * 2e9;
        }
        vector<vector<double>> d(n, vector<double>(n));
        rep(i, n) rep(j, n) d[i][j] = hypot(x[i] - x[j], y[i] - y[j]);
        Tsp<double> t(d, tc % 2 == 0);
        vll o(n);
        iota(o.begin(), o.end(), 0);
        for (ll i = n - 1; i > 0; i--) swap(o[i], o[rng.rnd(i + 1)]);
        t.set(o);
        double a0 = t.len();
        ll op = tc % 6;
        if (op == 0) t.two_opt(false);
        if (op == 1) t.two_opt(true);
        if (op == 2) t.or_opt(false);
        if (op == 3) t.or_opt(true);
        if (op == 4) t.ls(false);
        if (op == 5) t.ls(true);
        if (t.len() > a0 * (1 + 1e-12))
            fail("big worse");
    }
}
int main()
{
    ll hit = 0, tot = 0;
    big();
    rep(kind, 4) run<ll>(kind, hit, tot);
    rep(kind, 4) run<double>(kind, hit, tot);
    cout << "sa opt " << hit << "/" << tot << endl;
    if (hit * 10 < tot * 9)
        fail("sa too weak");
    cout << "ok" << endl;
}
