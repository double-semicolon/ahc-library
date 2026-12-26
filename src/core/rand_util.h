// 乱数の道具：並べ替え、重みに比例して選ぶ、重複なく k 個選ぶ
#pragma once
#include "../base.h"

template <typename T> void shuffle_vec(vector<T> &a)
{
    for (ll i = (ll)a.size() - 1; i > 0; i--) swap(a[i], a[rng.rnd(i + 1)]);
}

inline vll rand_perm(ll n)
{
    vll p(n);
    rep(i, n) p[i] = i;
    shuffle_vec(p);
    return p;
}

inline ll pick_weighted(const vector<double> &w)
{
    double s = 0;
    for (double x : w) s += x;
    double r = rng.rnd01() * s;
    ll last = 0;
    rep(i, w.size())
    {
        if (w[i] <= 0) continue;
        last = i;
        r -= w[i];
        if (r < 0) return i;
    }
    return last;
}

struct AliasTable
{
    ll n = 0;
    vector<double> pr;
    vector<int> al;
    AliasTable() {}
    AliasTable(const vector<double> &w) { build(w); }
    void build(const vector<double> &w)
    {
        n = w.size();
        pr.assign(n, 1.0);
        al.resize(n);
        double s = 0;
        for (double x : w) s += x;
        vector<double> q(n);
        vector<int> sm, lg;
        rep(i, n)
        {
            al[i] = i;
            q[i] = w[i] * n / s;
            (q[i] < 1.0 ? sm : lg).push_back(i);
        }
        while (!sm.empty() && !lg.empty())
        {
            int a = sm.back(), b = lg.back();
            sm.pop_back();
            pr[a] = q[a];
            al[a] = b;
            q[b] -= 1.0 - q[a];
            if (q[b] < 1.0)
            {
                lg.pop_back();
                sm.push_back(b);
            }
        }
    }
    ll pick() const
    {
        ll i = rng.rnd(n);
        return rng.rnd01() < pr[i] ? i : al[i];
    }
};

inline vll sample_k(ll n, ll k)
{
    vll r;
    r.reserve(k);
    if (k * 4 >= n)
    {
        vll p(n);
        rep(i, n) p[i] = i;
        rep(i, k)
        {
            swap(p[i], p[rng.rnd(i, n)]);
            r.push_back(p[i]);
        }
        return r;
    }
    unordered_set<ll> seen;
    while ((ll)r.size() < k)
    {
        ll x = rng.rnd(n);
        bool dup = false;
        if (k <= 32)
            for (ll y : r) dup |= y == x;
        else
            dup = !seen.insert(x).second;
        if (!dup) r.push_back(x);
    }
    return r;
}

inline pll rand_pair(ll n)
{
    ll a = rng.rnd(n), b = rng.rnd(n - 1);
    if (b >= a) b++;
    return {a, b};
}

inline pll rand_range(ll n)
{
    ll l = rng.rnd(n), r = rng.rnd(n);
    if (l > r) swap(l, r);
    return {l, r + 1};
}

inline double rand_normal()
{
    double u = 1.0 - rng.rnd01(), v = rng.rnd01();
    return sqrt(-2.0 * log(u)) * cos(2.0 * acos(-1.0) * v);
}
