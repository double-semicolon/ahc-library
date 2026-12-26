// 重みが1か所ずつ変わる中で、重みに比例して1つ選ぶ：BIT の上の二分探索
#pragma once
#include "../base.h"

template <class T>
struct WeightedPick
{
    ll n = 0, lg = 0;
    T tot = 0;
    vector<T> w, t;
    WeightedPick(ll n_ = 0) { init(n_); }
    WeightedPick(const vector<T> &w_) { build(w_); }
    void init(ll n_)
    {
        n = n_;
        tot = 0;
        w.assign(n, 0);
        t.assign(n + 1, 0);
        lg = 0;
        while ((2LL << lg) <= n) lg++;
    }
    void build(const vector<T> &w_)
    {
        init(w_.size());
        w = w_;
        rep(i, n)
        {
            t[i + 1] = w[i];
            tot += w[i];
        }
        rep(i, 1, n + 1)
        {
            ll j = i + (i & -i);
            if (j <= n) t[j] += t[i];
        }
    }
    void rebuild()
    {
        vector<T> a = w;
        build(a);
    }
    void set(ll i, T x)
    {
        T d = x - w[i];
        w[i] = x;
        tot += d;
        for (i++; i <= n; i += i & -i) t[i] += d;
    }
    void add(ll i, T d) { set(i, w[i] + d); }
    T get(ll i) const { return w[i]; }
    T total() const { return tot; }
    ll find(T r) const
    {
        if (n == 0) return -1;
        ll p = 0;
        for (ll b = 1LL << lg; b; b >>= 1)
        {
            if (p + b <= n && t[p + b] <= r)
            {
                p += b;
                r -= t[p];
            }
        }
        if (p >= n) p = n - 1;
        ll q = p;
        while (q >= 0 && !(w[q] > 0)) q--;
        if (q >= 0) return q;
        q = p;
        while (q < n && !(w[q] > 0)) q++;
        return q < n ? q : -1;
    }
    ll pick() const
    {
        if constexpr (is_integral_v<T>)
            return find((T)rng.rnd((ll)tot));
        else
            return find((T)(rng.rnd01() * tot));
    }
};
