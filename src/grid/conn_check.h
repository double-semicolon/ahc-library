// 連結の判定表：周り8マスだけ見て、そのマスを抜いても連結が切れないかを O(1) で答える
#pragma once
#include "../base.h"

struct ConnCheck
{
    bool ok4[256], ok8[256];
    ConnCheck()
    {
        const int pr[8] = {0, 0, 0, 1, 1, 2, 2, 2}, pc[8] = {0, 1, 2, 0, 2, 0, 1, 2};
        rep(m, 256) rep(t, 2)
        {
            int need = t == 0 ? (m & 0x5A) : m, got = 0;
            if (need)
            {
                got = need & -need;
                bool ch = true;
                while (ch)
                {
                    ch = false;
                    rep(i, 8) if ((got >> i & 1)) rep(j, 8) if ((m >> j & 1) && !(got >> j & 1))
                    {
                        int dr = abs(pr[i] - pr[j]), dc = abs(pc[i] - pc[j]);
                        if (t == 0 ? dr + dc == 1 : max(dr, dc) == 1) got |= 1 << j, ch = true;
                    }
                }
            }
            (t == 0 ? ok4 : ok8)[m] = need != 0 && (got & need) == need;
        }
    }
};
inline const ConnCheck conn_tab;

template <class F> inline int nb8(int r, int c, F f)
{
    return (int)f(r - 1, c - 1) | (int)f(r - 1, c) << 1 | (int)f(r - 1, c + 1) << 2 | (int)f(r, c - 1) << 3 | (int)f(r, c + 1) << 4 | (int)f(r + 1, c - 1) << 5 | (int)f(r + 1, c) << 6 | (int)f(r + 1, c + 1) << 7;
}

template <class T> inline int nb8(const T *a, int p, int w, T x)
{
    return (int)(a[p - w - 1] == x) | (int)(a[p - w] == x) << 1 | (int)(a[p - w + 1] == x) << 2 | (int)(a[p - 1] == x) << 3 | (int)(a[p + 1] == x) << 4 | (int)(a[p + w - 1] == x) << 5 | (int)(a[p + w] == x) << 6 | (int)(a[p + w + 1] == x) << 7;
}
