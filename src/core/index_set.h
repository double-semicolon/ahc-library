// 0〜N-1 の数の集合：追加・削除・含むか・ランダムに1つ取るが O(1)
#pragma once
#include "../base.h"

struct IndexSet
{
    vector<int> v, pos;
    IndexSet(ll n = 0) : pos(n, -1) { v.reserve(n); }
    ll size() const { return v.size(); }
    bool empty() const { return v.empty(); }
    bool has(ll x) const { return pos[x] >= 0; }
    bool add(ll x)
    {
        if (pos[x] >= 0) return false;
        pos[x] = v.size();
        v.push_back(x);
        return true;
    }
    bool del(ll x)
    {
        int p = pos[x];
        if (p < 0) return false;
        int y = v.back();
        v[p] = y;
        pos[y] = p;
        v.pop_back();
        pos[x] = -1;
        return true;
    }
    ll operator[](ll i) const { return v[i]; }
    ll pick() const { return v[rng.rnd(v.size())]; }
    void clear()
    {
        for (int x : v) pos[x] = -1;
        v.clear();
    }
    void fill()
    {
        ll n = pos.size();
        v.resize(n);
        rep(i, n) v[i] = pos[i] = i;
    }
    auto begin() const { return v.begin(); }
    auto end() const { return v.end(); }
};
