// 巡回路：距離の表から、最近傍法・2-opt・Or-opt・焼きなましで路を作って良くする
#pragma once
#include "../base.h"

template <class T> struct Tsp
{
    ll n, m, K = 0;
    bool cyc, fs = true, fe = false;
    double eps = 1e-9;
    vector<T> d;
    vector<int> q, pos, nb;
    Tsp(const vector<vector<T>> &a, bool c = true) : n(a.size()), m(a.size() + 1), cyc(c), d((a.size() + 1) * (a.size() + 1), T(0))
    {
        rep(i, n) rep(j, n) d[i * m + j] = a[i][j];
        if (is_floating_point_v<T>)
            for (T v : d) eps = max(eps, fabs((double)v) * 1e-12);
        vll o(n);
        iota(o.begin(), o.end(), 0);
        set(o);
        knn(10);
    }
    T D(ll u, ll v) const { return d[u * m + v]; }
    ll lo() const { return (cyc || fs) ? 2 : 1; }
    ll hi() const { return (!cyc && fe) ? n - 1 : n; }
    void set(const vll &o)
    {
        assert((ll)o.size() == n);
        q.assign(n + 2, n);
        pos.assign(n + 1, 0);
        rep(i, n) q[i + 1] = o[i], pos[o[i]] = i + 1;
        if (cyc && n > 0)
            q[n + 1] = q[1];
    }
    vll ord() const { return vll(q.begin() + 1, q.begin() + n + 1); }
    T len() const
    {
        T s = 0;
        rep(i, 1, n + 1) s += D(q[i], q[i + 1]);
        return s;
    }
    void knn(ll k)
    {
        K = max(0LL, min(k, n - 1));
        nb.assign(n * K, 0);
        vector<int> o;
        rep(i, n)
        {
            o.clear();
            rep(j, n) if (j != i) o.push_back(j);
            partial_sort(o.begin(), o.begin() + K, o.end(), [&](int x, int y) { return D(i, x) < D(i, y); });
            rep(k2, K) nb[i * K + k2] = o[k2];
        }
    }
    void nn(ll s = 0, ll e = -1)
    {
        vll o;
        vector<char> us(n, 0);
        ll c = s;
        us[s] = 1;
        o.push_back(s);
        if (e >= 0)
            us[e] = 1;
        while (true)
        {
            ll b = -1;
            rep(j, n) if (!us[j] && (b < 0 || D(c, j) < D(c, b))) b = j;
            if (b < 0)
                break;
            us[b] = 1;
            o.push_back(b);
            c = b;
        }
        if (e >= 0 && e != s)
            o.push_back(e);
        set(o);
    }
    T d2(ll l, ll r) const { return D(q[l - 1], q[r]) + D(q[l], q[r + 1]) - D(q[l - 1], q[l]) - D(q[r], q[r + 1]); }
    void rv(ll l, ll r)
    {
        while (l < r)
        {
            swap(q[l], q[r]);
            pos[q[l]] = l;
            pos[q[r]] = r;
            l++, r--;
        }
    }
    bool fix(ll &l, ll &r) const
    {
        if (cyc && l == 1)
            l = r + 1, r = n;
        return l >= lo() && r <= hi() && l < r;
    }
    T dor(ll i, ll j, ll k, bool &rv2) const
    {
        ll L = q[i - 1], R = q[j + 1], a = q[i], b = q[j], U = q[k], V = q[k + 1];
        T rem = D(L, a) + D(b, R) - D(L, R);
        T x = D(U, a) + D(b, V), y = D(U, b) + D(a, V);
        rv2 = y < x;
        return min(x, y) - D(U, V) - rem;
    }
    void mv(ll i, ll j, ll k, bool rv2)
    {
        ll w = j - i + 1, l, r, s;
        if (k > j)
        {
            rotate(q.begin() + i, q.begin() + j + 1, q.begin() + k + 1);
            l = i, r = k, s = k - w + 1;
        }
        else
        {
            rotate(q.begin() + k + 1, q.begin() + i, q.begin() + j + 1);
            l = k + 1, r = j, s = k + 1;
        }
        if (rv2)
            reverse(q.begin() + s, q.begin() + s + w);
        rep(x, l, r + 1) pos[q[x]] = x;
    }
    bool okk(ll i, ll j, ll k) const { return k >= lo() - 1 && k <= hi() && (k < i - 1 || k > j); }
    bool two_opt(bool nr = false)
    {
        bool any = false, upd = true;
        while (upd)
        {
            upd = false;
            if (!nr)
            {
                rep(l, lo(), hi()) rep(r, l + 1, hi() + 1) if ((double)d2(l, r) < -eps) rv(l, r), upd = true;
            }
            else
            {
                rep(a, n) rep(dir, 2)
                {
                    bool done = false;
                    rep(t, K)
                    {
                        ll i = pos[a], b = nb[a * K + t], j = pos[b];
                        ll c = dir == 0 ? q[i + 1] : (i == 1 && cyc ? q[n] : q[i - 1]);
                        if (D(a, c) <= D(a, b))
                            break;
                        ll l = min(i, j) + (dir == 0), r = max(i, j) - (dir == 1);
                        if (fix(l, r) && (double)d2(l, r) < -eps)
                        {
                            rv(l, r);
                            upd = done = true;
                            break;
                        }
                    }
                    if (done)
                        dir = -1;
                }
            }
            any |= upd;
        }
        return any;
    }
    bool or_opt(bool nr = false)
    {
        bool any = false, upd = true;
        while (upd)
        {
            upd = false;
            rep(i, lo(), hi() + 1) rep(w, 1, 4)
            {
                ll j = i + w - 1;
                if (j > hi())
                    break;
                bool rv2 = false, done = false;
                if (!nr)
                {
                    rep(k, lo() - 1, hi() + 1) if (okk(i, j, k) && (double)dor(i, j, k, rv2) < -eps)
                    {
                        mv(i, j, k, rv2);
                        done = true;
                        break;
                    }
                }
                else
                {
                    rep(e, 2) rep(t, K) rep(g, 2)
                    {
                        if (done)
                            break;
                        ll a = e ? q[j] : q[i], k = pos[nb[a * K + t]] - g;
                        if (okk(i, j, k) && (double)dor(i, j, k, rv2) < -eps)
                            mv(i, j, k, rv2), done = true;
                    }
                }
                if (done)
                {
                    upd = true;
                    break;
                }
            }
            any |= upd;
        }
        return any;
    }
    void ls(bool nr = false)
    {
        while (true)
        {
            bool c = two_opt(nr);
            c |= or_opt(nr);
            if (!c)
                break;
        }
    }
    ll sa(double until, double t0 = -1, double t1 = -1)
    {
        if (n < 4 || K == 0 || hi() - lo() < 1)
            return 0;
        double st = timer.ms(), cur = (double)len(), bs = cur;
        if (t0 < 0)
            t0 = cur / n * 0.3;
        if (t1 < 0)
            t1 = t0 * 0.02;
        vector<int> bq = q;
        double tp = t0;
        ll it = 0;
        while (true)
        {
            if ((it & 255) == 0)
            {
                double now = timer.ms();
                if (now >= until)
                    break;
                tp = t0 * pow(t1 / t0, (now - st) / (until - st));
            }
            it++;
            ll i = rng.rnd(lo(), hi() + 1);
            double dl;
            if (rng.next() & 1)
            {
                ll a = q[i], j = pos[nb[a * K + rng.rnd(K)]], dir = rng.next() & 1;
                ll l = min(i, j) + (dir == 0), r = max(i, j) - (dir == 1);
                if (!fix(l, r))
                    continue;
                dl = (double)d2(l, r);
                if (dl <= 0 || rng.rnd01() < exp(-dl / tp))
                    rv(l, r), cur += dl;
                else
                    continue;
            }
            else
            {
                ll j = i + rng.rnd(3);
                if (j > hi())
                    continue;
                ll a = (rng.next() & 1) ? q[j] : q[i], k = pos[nb[a * K + rng.rnd(K)]] - (ll)(rng.next() & 1);
                if (!okk(i, j, k))
                    continue;
                bool rv2;
                dl = (double)dor(i, j, k, rv2);
                if (dl <= 0 || rng.rnd01() < exp(-dl / tp))
                    mv(i, j, k, rv2), cur += dl;
                else
                    continue;
            }
            if (cur < bs - 1e-9)
                bs = cur, bq = q;
        }
        q = bq;
        rep(x, 1, n + 1) pos[q[x]] = x;
        return it;
    }
};
