#include "base.h"
#include "pattern/kick_0.inc"

int main()
{
    rep(tc, 5)
    {
        ll n = 40 + tc * 15;
        Ils s;
        s.n = n;
        s.x.resize(n);
        s.y.resize(n);
        rep(i, n) s.x[i] = rng.rnd(1000), s.y[i] = rng.rnd(1000);
        s.init();
        assert((ll)s.p.size() == n);
        rep(a, n) rep(b, n) assert(abs(s.d(a, b) - hypot(s.x[a] - s.x[b], s.y[a] - s.y[b])) < 1e-9);
        assert(abs(s.len - s.calc()) < 1e-6);
        double l0 = s.len;
        s.climb();
        assert(abs(s.len - s.calc()) < 1e-6);
        assert(s.len <= l0 + 1e-9);
        rep(i, n - 2) rep(j, i + 2, n)
        {
            if (i == 0 && j == n - 1)
                continue;
            int a = s.p[i], b = s.p[i + 1], c = s.p[j], e = s.p[(j + 1) % n];
            assert(s.d(a, c) + s.d(b, e) - s.d(a, b) - s.d(c, e) >= -1e-9);
        }
        for (ll w : {3LL, 5LL, 10LL, n / 2, n - 1})
        {
            rep(t, 20)
            {
                set<pair<int, int>> e0;
                rep(i, n)
                {
                    int a = s.p[i], b = s.p[(i + 1) % n];
                    e0.insert({a, b});
                }
                s.kick(w);
                assert(abs(s.len - s.calc()) < 1e-6);
                ll diff = 0;
                rep(i, n)
                {
                    int a = s.p[i], b = s.p[(i + 1) % n];
                    if (!e0.count({a, b}))
                        diff++;
                }
                assert(diff == 4);
                vector<int> q = s.p;
                sort(all(q));
                rep(i, n) assert(q[i] == i);
            }
            s.climb();
            double cur = s.len;
            rep(t, 30)
            {
                bool r = s.step(w);
                assert(abs(s.len - s.calc()) < 1e-6);
                assert(s.len <= cur + 1e-9);
                assert(r == (s.len < cur));
                cur = s.len;
            }
        }
        double l1 = s.len;
        timer.reset();
        s.run(50, 10);
        assert(s.len <= l1 + 1e-9);
        assert(abs(s.len - s.calc()) < 1e-6);
        vector<int> q = s.p;
        sort(all(q));
        rep(i, n) assert(q[i] == i);
    }
    cout << "ok" << lf;
}
