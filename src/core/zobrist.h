// Zobrist ハッシュ：位置×値ごとの乱数の xor で、状態のハッシュを差分で更新する
#pragma once
#include "../base.h"

struct Zobrist
{
    ll n = 0, k = 0;
    vector<ull> t;
    Zobrist() {}
    Zobrist(ll n_, ll k_ = 1) { init(n_, k_); }
    void init(ll n_, ll k_ = 1)
    {
        n = n_;
        k = k_;
        t.resize(n * k);
        for (ull &x : t)
        {
            ull z = rng.next();
            z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
            z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
            x = z ^ (z >> 31);
        }
    }
    ull operator()(ll p, ll v = 0) const { return t[p * k + v]; }
    template <class A> ull calc(const A &a) const
    {
        ull h = 0;
        rep(i, n) h ^= t[i * k + a[i]];
        return h;
    }
};
