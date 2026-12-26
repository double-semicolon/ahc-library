// ビットボード：マス目を行ごとの 64 ビットで持ち、ずらし・塗り広げ・個数をまとめて計算する（幅 64 以下）
#pragma once
#include "../base.h"

inline ull row_fill(ull s, ull m)
{
    ull a = s & m, p = m;
    a |= (m ^ (m + a)) & m;
    a |= p & (a >> 1);
    p &= p >> 1;
    a |= p & (a >> 2);
    p &= p >> 2;
    a |= p & (a >> 4);
    p &= p >> 4;
    a |= p & (a >> 8);
    p &= p >> 8;
    a |= p & (a >> 16);
    p &= p >> 16;
    a |= p & (a >> 32);
    return a;
}

struct BitBoard
{
    int h, w;
    ull full;
    array<ull, 64> a;
    BitBoard(int h_, int w_) : h(h_), w(w_), full(w_ == 64 ? ~0ULL : (1ULL << w_) - 1)
    {
        assert(1 <= h && h <= 64 && 1 <= w && w <= 64);
        a.fill(0);
    }
    bool get(int r, int c) const { return a[r] >> c & 1; }
    void set(int r, int c) { a[r] |= 1ULL << c; }
    void reset(int r, int c) { a[r] &= ~(1ULL << c); }
    void flip(int r, int c) { a[r] ^= 1ULL << c; }
    int count() const
    {
        int s = 0;
        rep(r, h) s += popcount(a[r]);
        return s;
    }
    bool none() const
    {
        rep(r, h) if (a[r]) return false;
        return true;
    }
    bool operator==(const BitBoard &o) const
    {
        rep(r, h) if (a[r] != o.a[r]) return false;
        return true;
    }
    BitBoard operator&(const BitBoard &o) const
    {
        BitBoard x = *this;
        rep(r, h) x.a[r] &= o.a[r];
        return x;
    }
    BitBoard operator|(const BitBoard &o) const
    {
        BitBoard x = *this;
        rep(r, h) x.a[r] |= o.a[r];
        return x;
    }
    BitBoard operator^(const BitBoard &o) const
    {
        BitBoard x = *this;
        rep(r, h) x.a[r] ^= o.a[r];
        return x;
    }
    BitBoard operator~() const
    {
        BitBoard x = *this;
        rep(r, h) x.a[r] = ~a[r] & full;
        return x;
    }
    BitBoard up() const
    {
        BitBoard x(h, w);
        rep(r, h - 1) x.a[r] = a[r + 1];
        return x;
    }
    BitBoard down() const
    {
        BitBoard x(h, w);
        rep(r, 1, h) x.a[r] = a[r - 1];
        return x;
    }
    BitBoard left() const
    {
        BitBoard x(h, w);
        rep(r, h) x.a[r] = a[r] >> 1;
        return x;
    }
    BitBoard right() const
    {
        BitBoard x(h, w);
        rep(r, h) x.a[r] = (a[r] << 1) & full;
        return x;
    }
    BitBoard expand() const
    {
        BitBoard x(h, w);
        rep(r, h)
        {
            ull t = a[r] | a[r] >> 1 | a[r] << 1;
            if (r > 0) t |= a[r - 1];
            if (r + 1 < h) t |= a[r + 1];
            x.a[r] = t & full;
        }
        return x;
    }
    BitBoard flood(const BitBoard &m) const
    {
        BitBoard x(h, w);
        rep(r, h) x.a[r] = a[r] & m.a[r];
        bool ch = true;
        while (ch)
        {
            ch = false;
            rep(r, h)
            {
                ull t = x.a[r];
                if (r > 0) t |= x.a[r - 1];
                if (r + 1 < h) t |= x.a[r + 1];
                t = row_fill(t, m.a[r]);
                if (t != x.a[r]) x.a[r] = t, ch = true;
            }
            if (!ch) break;
            for (int r = h - 1; r >= 0; r--)
            {
                ull t = x.a[r];
                if (r > 0) t |= x.a[r - 1];
                if (r + 1 < h) t |= x.a[r + 1];
                t = row_fill(t, m.a[r]);
                if (t != x.a[r]) x.a[r] = t, ch = true;
            }
        }
        return x;
    }
    bool connected() const
    {
        rep(r, h) if (a[r])
        {
            BitBoard s(h, w);
            s.a[r] = a[r] & -a[r];
            return s.flood(*this) == *this;
        }
        return true;
    }
    int comps() const
    {
        BitBoard rest = *this;
        int k = 0;
        rep(r, h) while (rest.a[r])
        {
            BitBoard s(h, w);
            s.a[r] = rest.a[r] & -rest.a[r];
            rest = rest ^ s.flood(rest);
            k++;
        }
        return k;
    }
};
