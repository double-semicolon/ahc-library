// 上位 k 個の和：値の追加・削除のたびに差分で持つ（multiset 2つ／値が小さいときの表）
#pragma once
#include "../base.h"

struct TopKSum
{
    ll k = 0, s = 0;
    multiset<ll> hi, lo;
    TopKSum(ll k_ = 0) : k(k_) {}
    void fix()
    {
        while ((ll)hi.size() < k && !lo.empty())
        {
            auto it = prev(lo.end());
            s += *it;
            hi.insert(*it);
            lo.erase(it);
        }
        while ((ll)hi.size() > k)
        {
            auto it = hi.begin();
            s -= *it;
            lo.insert(*it);
            hi.erase(it);
        }
    }
    void add(ll x)
    {
        if ((ll)hi.size() < k || (!hi.empty() && x > *hi.begin()))
        {
            hi.insert(x);
            s += x;
        }
        else
            lo.insert(x);
        fix();
    }
    bool del(ll x)
    {
        if (!hi.empty() && x >= *hi.begin())
        {
            auto it = hi.find(x);
            if (it == hi.end()) return false;
            hi.erase(it);
            s -= x;
        }
        else
        {
            auto it = lo.find(x);
            if (it == lo.end()) return false;
            lo.erase(it);
        }
        fix();
        return true;
    }
    void change(ll x, ll y)
    {
        if (del(x)) add(y);
    }
    void set_k(ll k_)
    {
        k = k_;
        fix();
    }
    ll get() const { return s; }
    ll size() const { return hi.size() + lo.size(); }
    ll border() const { return hi.empty() ? INF : *hi.begin(); }
    void clear()
    {
        hi.clear();
        lo.clear();
        s = 0;
    }
};

struct TopKTable
{
    ll V = 0, k = 0, lg = 0;
    vll c, t;
    TopKTable(ll V_ = 0, ll k_ = 0) : V(V_), k(k_), c(V_ + 1, 0), t(V_ + 1, 0)
    {
        while ((2LL << lg) <= V) lg++;
    }
    void upd(ll x, ll d)
    {
        for (ll i = V - x; i <= V; i += i & -i)
        {
            c[i] += d;
            t[i] += d * x;
        }
    }
    void add(ll x) { upd(x, 1); }
    void del(ll x) { upd(x, -1); }
    void change(ll x, ll y)
    {
        upd(x, -1);
        upd(y, 1);
    }
    ll get(ll kk) const
    {
        ll p = 0, r = kk, s = 0;
        for (ll b = 1LL << lg; b; b >>= 1)
        {
            if (p + b <= V && c[p + b] <= r)
            {
                p += b;
                r -= c[p];
                s += t[p];
            }
        }
        if (p < V) s += r * (V - 1 - p);
        return s;
    }
    ll get() const { return get(k); }
};
