// 大きさの上限が決まった可変長配列：ヒープを使わないのでコピーが速い
#pragma once
#include "../base.h"

template <typename T, int N> struct SVec
{
    int n = 0;
    T a[N];
    SVec() {}
    ll size() const { return n; }
    bool empty() const { return n == 0; }
    bool full() const { return n == N; }
    void push_back(const T &x)
    {
        assert(n < N);
        a[n++] = x;
    }
    void pop_back()
    {
        assert(n > 0);
        n--;
    }
    T &back() { return a[n - 1]; }
    const T &back() const { return a[n - 1]; }
    T &operator[](ll i) { return a[i]; }
    const T &operator[](ll i) const { return a[i]; }
    void clear() { n = 0; }
    void resize(ll m, const T &x = T())
    {
        assert(m <= N);
        for (ll i = n; i < m; i++) a[i] = x;
        n = m;
    }
    void erase_fast(ll i) { a[i] = a[--n]; }
    void erase(ll i)
    {
        for (ll j = i; j + 1 < n; j++) a[j] = a[j + 1];
        n--;
    }
    void insert(ll i, const T &x)
    {
        assert(n < N);
        for (ll j = n; j > i; j--) a[j] = a[j - 1];
        a[i] = x;
        n++;
    }
    T *begin() { return a; }
    T *end() { return a + n; }
    const T *begin() const { return a; }
    const T *end() const { return a + n; }
};
