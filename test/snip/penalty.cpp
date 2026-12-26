#include "base.h"
#include "pattern/penalty_0.inc"

void gen(ll N, ll M, double tight, ull seed)
{
    rng.seed(seed * 1000003 + 12345);
    rep(i, 20) rng.next();
    n = N, m = M;
    w.assign(n, 0);
    val.assign(n, vll(m, 0));
    ll tot = 0;
    rep(i, n)
    {
        w[i] = rng.rnd(10, 101);
        tot += w[i];
        rep(b, m) val[i][b] = rng.rnd(0, 101);
    }
    cap.assign(m, 0);
    rep(b, m) cap[b] = (ll)(tot * tight / m);
}

void chk()
{
    vll l2(m, 0);
    ll s2 = 0, o2 = 0;
    rep(i, n)
    {
        assert(0 <= pos[i] && pos[i] < m);
        l2[pos[i]] += w[i];
        s2 += val[i][pos[i]];
    }
    rep(b, m) o2 += max(0LL, l2[b] - cap[b]);
    assert(l2 == load);
    assert(s2 == sc);
    assert(o2 == over);
}

int main()
{
    rep(c, 6)
    {
        double tight = c < 3 ? 1.03 : 1.3;
        gen(40, 8, tight, c + 1);
        init();
        chk();
        rep(k, 2000)
        {
            put(rng.rnd(n), rng.rnd(m));
            if (k % 100 == 0) chk();
        }
        chk();
        bool f = fix();
        chk();
        assert(f == (over == 0));
        if (c >= 3) assert(f);

        vll r = solve(150, 10, 0.5, 1, 100);
        chk();
        if (c >= 3) assert(!r.empty());
        if (!r.empty())
        {
            assert((ll)r.size() == n);
            vll l2(m, 0);
            ll s2 = 0;
            rep(i, n) l2[r[i]] += w[i], s2 += val[i][r[i]];
            rep(b, m) assert(l2[b] <= cap[b]);
            init();
            if (over == 0) assert(s2 >= sc);
        }
    }
    cout << "ok" << lf;
}
