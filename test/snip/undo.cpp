#include "base.h"
#include "pattern/undo_0.inc"

Seq make(ll n, ull sd)
{
    Rng r;
    r.seed(sd);
    Seq s;
    s.n = n;
    s.a.resize(n);
    rep(i, n) s.a[i] = r.rnd(0, 1000);
    s.sc = s.full();
    return s;
}

int main()
{
    rep(tc, 60)
    {
        ll n = rng.rnd(2, 40), len = rng.rnd(2, 12);
        ull sd = rng.next() | 1;
        ull st = rng.next() | 1;
        vector<Seq> v;
        rep(m, 4)
        {
            Seq s = make(n, sd);
            ll s0 = s.sc;
            rng.seed(st);
            if (m == 0)
                climbInv(s, 500, len);
            if (m == 1)
                climbLog(s, 500, len);
            if (m == 2)
                climbCopy(s, 500, len);
            if (m == 3)
                climbPart(s, 500, len);
            assert(s.sc == s.full());
            assert(s.sc <= s0);
            assert(s.h.empty());
            v.pub(s);
        }
        rep(m, 1, 4) assert(v[m].a == v[0].a && v[m].sc == v[0].sc);
        Seq o = make(n, sd);
        vll x = o.a, y = v[0].a;
        sort(all(x));
        sort(all(y));
        assert(x == y);
    }
    {
        Seq s = make(30, 7);
        s.lg = true;
        vll a0 = s.a;
        ll b = s.sc;
        s.rev(3, 20);
        s.rev(10, 25);
        s.rev(0, 30);
        assert(s.sc == s.full());
        s.back();
        assert(s.a == a0 && s.sc == b);
    }
    cout << "ok" << lf;
    return 0;
}
