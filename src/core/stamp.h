// 時刻印つきの配列：全部を元の値に戻す操作が O(1)
#pragma once
#include "../base.h"

struct Stamp
{
    vector<int> t;
    int now = 1;
    Stamp(ll n = 0) : t(n, 0) {}
    bool has(ll i) const { return t[i] == now; }
    void set(ll i) { t[i] = now; }
    void unset(ll i) { t[i] = 0; }
    bool visit(ll i)
    {
        if (t[i] == now) return false;
        t[i] = now;
        return true;
    }
    void clear()
    {
        if (++now == INT_MAX)
        {
            fill(t.begin(), t.end(), 0);
            now = 1;
        }
    }
};

template <typename T> struct StampArr
{
    vector<int> t;
    vector<T> a;
    T def;
    int now = 1;
    StampArr(ll n = 0, T d = T()) : t(n, 0), a(n, d), def(d) {}
    T get(ll i) const { return t[i] == now ? a[i] : def; }
    void set(ll i, T x)
    {
        t[i] = now;
        a[i] = x;
    }
    T &ref(ll i)
    {
        if (t[i] != now)
        {
            t[i] = now;
            a[i] = def;
        }
        return a[i];
    }
    void clear()
    {
        if (++now == INT_MAX)
        {
            fill(t.begin(), t.end(), 0);
            now = 1;
        }
    }
};
