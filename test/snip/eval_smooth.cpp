#include "base.h"
#include "pattern/eval_smooth_0.inc"

void chk()
{
    vll l2(m, 0);
    ll c2 = 0, k2 = 0;
    rep(i, n)
    {
        assert(0 <= pos[i] && pos[i] < m);
        l2[pos[i]] += w[i];
    }
    rep(b, m) c2 += l2[b] >= L, k2 += max(0LL, L - l2[b]);
    assert(l2 == load);
    assert(c2 == cnt);
    assert(k2 == lack);
}

ll score(const vll& r)
{
    vll l2(m, 0);
    rep(i, n) l2[r[i]] += w[i];
    ll c = 0;
    rep(b, m) c += l2[b] >= L;
    return c;
}

int main()
{
    rep(c, 4)
    {
        rng.seed(c * 7919 + 4242);
        rep(i, 20) rng.next();
        n = 200, m = 20;
        w.assign(n, 0);
        ll tot = 0;
        rep(i, n) w[i] = rng.rnd(1, 1001), tot += w[i];
        L = (ll)(tot * (c < 2 ? 0.97 : 1.05) / m);

        vll r0 = solve(5, 300);
        chk();
        rep(k, 2000)
        {
            put(rng.rnd(n), rng.rnd(m));
            if (k % 100 == 0) chk();
        }
        chk();

        vll r = solve(150, 300);
        chk();
        assert((ll)r.size() == n);
        ll s = score(r);
        assert(s >= cnt);
        if (c < 2) assert(s == m);
        else assert(s >= m * 8 / 10 && s <= m - 1);
    }
    cout << "ok" << lf;
}
