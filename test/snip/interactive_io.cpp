#include "base.h"
#define LOCAL
#include "pattern/interactive_io_0.inc"

int main()
{
    ll tot = 0;
    rep(it, 50)
    {
        ll n = rng.rnd(1, 30);
        double sd = it % 2 ? 3.0 : 0.0;
        vll tr(n);
        rep(i, n) tr[i] = rng.rnd(0, 100);
        ostringstream in;
        in << n << " " << n << " " << sd << "\n";
        rep(i, n) in << tr[i] << " ";
        istringstream is(in.str());
        ostringstream os, es;
        auto ob = cout.rdbuf(os.rdbuf());
        auto ib = cin.rdbuf(is.rdbuf());
        auto eb = cerr.rdbuf(es.rdbuf());
        Judge jd;
        jd.jr.seed(it * 7919 + 1);
        jd.init();
        ll e = solve(jd);
        cout.rdbuf(ob);
        cin.rdbuf(ib);
        cerr.rdbuf(eb);
        assert(jd.loc && jd.used == n && e >= 0);
        if (sd == 0) assert(e == 0);
        assert(e <= n * 20);
        tot += e;
        istringstream rs(os.str());
        rep(i, n)
        {
            ll k, a;
            rs >> k >> a;
            assert(k == 1 && a == i);
        }
        ll se2 = 0;
        rep(i, n)
        {
            ll g;
            rs >> g;
            se2 += abs(g - tr[i]);
        }
        assert(se2 == e);
        assert(es.str().find("err = ") == 0);
    }
    assert(tot > 0);
    cout << "ok" << lf;
}
