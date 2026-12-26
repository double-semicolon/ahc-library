// 64 ビットのキー用の集合 HashSet と表 HashMap：配列に直接置く方式、全部消すのが O(1)
#pragma once
#include "../base.h"

struct HashSet
{
    struct Slot
    {
        ull key;
        unsigned gen;
    };
    vector<Slot> a;
    ll cap = 0, cnt = 0;
    int sh = 0;
    unsigned cur = 1;
    HashSet() {}
    HashSet(ll cap_) { init(cap_); }
    void init(ll cap_)
    {
        cap = cap_;
        int lg = 4;
        while ((1LL << lg) < cap * 2) lg++;
        sh = 64 - lg;
        a.assign(1LL << lg, Slot{0, 0});
        cur = 1;
        cnt = 0;
    }
    size_t slot(ull x) const
    {
        size_t m = a.size() - 1, i = (x * 0x9e3779b97f4a7c15ULL) >> sh;
        while (a[i].gen == cur && a[i].key != x) i = (i + 1) & m;
        return i;
    }
    bool contains(ull x) const { return a[slot(x)].gen == cur; }
    bool insert(ull x)
    {
        size_t i = slot(x);
        if (a[i].gen == cur) return false;
        assert(cnt < cap);
        a[i] = Slot{x, cur};
        cnt++;
        return true;
    }
    bool erase(ull x)
    {
        size_t m = a.size() - 1, i = slot(x);
        if (a[i].gen != cur) return false;
        cnt--;
        for (size_t j = (i + 1) & m; a[j].gen == cur; j = (j + 1) & m)
        {
            size_t k = (a[j].key * 0x9e3779b97f4a7c15ULL) >> sh;
            if (((j - k) & m) >= ((j - i) & m))
            {
                a[i] = a[j];
                i = j;
            }
        }
        a[i].gen = cur - 1;
        return true;
    }
    ll size() const { return cnt; }
    void clear()
    {
        cnt = 0;
        if (++cur == 0)
        {
            for (Slot &s : a) s.gen = 0;
            cur = 1;
        }
    }
};

template <class V> struct HashMap
{
    struct Slot
    {
        ull key;
        unsigned gen;
        V val;
    };
    vector<Slot> a;
    ll cap = 0, cnt = 0;
    int sh = 0;
    unsigned cur = 1;
    HashMap() {}
    HashMap(ll cap_) { init(cap_); }
    void init(ll cap_)
    {
        cap = cap_;
        int lg = 4;
        while ((1LL << lg) < cap * 2) lg++;
        sh = 64 - lg;
        a.assign(1LL << lg, Slot{0, 0, V()});
        cur = 1;
        cnt = 0;
    }
    size_t slot(ull x) const
    {
        size_t m = a.size() - 1, i = (x * 0x9e3779b97f4a7c15ULL) >> sh;
        while (a[i].gen == cur && a[i].key != x) i = (i + 1) & m;
        return i;
    }
    bool contains(ull x) const { return a[slot(x)].gen == cur; }
    V *find(ull x)
    {
        size_t i = slot(x);
        return a[i].gen == cur ? &a[i].val : nullptr;
    }
    V &operator[](ull x)
    {
        size_t i = slot(x);
        if (a[i].gen != cur)
        {
            assert(cnt < cap);
            a[i] = Slot{x, cur, V()};
            cnt++;
        }
        return a[i].val;
    }
    bool erase(ull x)
    {
        size_t m = a.size() - 1, i = slot(x);
        if (a[i].gen != cur) return false;
        cnt--;
        for (size_t j = (i + 1) & m; a[j].gen == cur; j = (j + 1) & m)
        {
            size_t k = (a[j].key * 0x9e3779b97f4a7c15ULL) >> sh;
            if (((j - k) & m) >= ((j - i) & m))
            {
                a[i] = a[j];
                i = j;
            }
        }
        a[i].gen = cur - 1;
        return true;
    }
    ll size() const { return cnt; }
    void clear()
    {
        cnt = 0;
        if (++cur == 0)
        {
            for (Slot &s : a) s.gen = 0;
            cur = 1;
        }
    }
};
