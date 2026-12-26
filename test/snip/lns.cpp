#include "base.h"
#include "pattern/lns_0.inc"

int main()
{
    rep(tc, 5)
    {
        ll n = 30 + tc * 20;
        Lns s;
        s.n = n;
        s.x.resize(n);
        s.y.resize(n);
        rep(i, n) s.x[i] = rng.rnd(1000), s.y[i] = rng.rnd(1000);
        s.init();
        auto perm = [&]() {
            assert((ll)s.p.size() == n);
            vector<int> q = s.p;
            sort(all(q));
            rep(i, n) assert(q[i] == i);
        };
        perm();
        assert(abs(s.len - s.calc()) < 1e-6);
        rep(i, n) rep(j, n - 2) assert(s.d(i, s.nb[i][j]) <= s.d(i, s.nb[i][j + 1]));
        for (ll k : {1LL, 2LL, 5LL, 12LL, n})
        {
            vector<int> r = s.pick(k);
            assert((ll)r.size() == k);
            vector<int> u = r;
            sort(all(u));
            assert(unique(all(u)) == u.end());
            vector<int> keep = s.p;
            s.cut(r);
            assert((ll)s.p.size() == n - k);
            for (int v : s.p)
                assert(find(all(r), v) == r.end());
            s.repair(r);
            perm();
            s.p = keep;
            double cur = s.len;
            rep(t, 200)
            {
                bool ok = s.step(k);
                perm();
                assert(abs(s.len - s.calc()) < 1e-6);
                assert(s.len <= cur + 1e-9);
                if (!ok)
                    assert(s.len == cur);
                cur = s.len;
            }
        }
        double l1 = s.len;
        timer.reset();
        s.run(50, 8);
        perm();
        assert(s.len <= l1 + 1e-6);
        assert(abs(s.len - s.calc()) < 1e-6);
    }
    cout << "ok" << lf;
}
