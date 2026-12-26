#include "base.h"
#include "pattern/est_then_opt_0.inc"

int main(int argc, char **argv)
{
    ll t = argc > 1 ? atoll(argv[1]) : 300;
    ll n = 10, turns = 200;
    double pm = 50, ps = 10, sd = 20;
    {
        vector<Arm> a(3);
        a[1].k = 4, a[1].s = 4 * 70;
        assert(pick_arm(a, pm, ps, sd, 0, 0) == 1);
        assert(pick_arm(a, pm, ps, sd, 1, 100) != 1);
        a[2].k = 1000000, a[2].s = 1000000 * 90.0;
        assert(pick_arm(a, pm, ps, sd, 2, 0) == 2);
    }
    double res[6] = {0, 0, 0, 0, 0, 0};
    const char *nm[6] = {"mean only", "optimistic c=1", "optimistic c=2", "sampling", "3 each then mean", "random"};
    rep(md, 6) rep(it, t)
    {
        vector<double> tr(n);
        rep(i, n) tr[i] = nrand(pm, ps);
        double bst = *max_element(tr.begin(), tr.end()), got = 0;
        vector<Arm> a(n);
        rep(tn, turns)
        {
            ll i;
            if (md == 0) i = pick_arm(a, pm, ps, sd, 0, 0);
            if (md == 1) i = pick_arm(a, pm, ps, sd, 1, 1);
            if (md == 2) i = pick_arm(a, pm, ps, sd, 1, 2);
            if (md == 3) i = pick_arm(a, pm, ps, sd, 2, 0);
            if (md == 4) i = tn < 3 * n ? tn % n : pick_arm(a, pm, ps, sd, 0, 0);
            if (md == 5) i = rng.rnd(n);
            assert(0 <= i && i < n);
            a[i].k++;
            a[i].s += nrand(tr[i], sd);
            got += tr[i];
        }
        res[md] += (bst * turns - got) / turns / t;
    }
    if (argc > 1) rep(md, 6) cout << nm[md] << ": loss per turn " << res[md] << lf;
    assert(res[1] < res[5] && res[3] < res[5] && res[0] < res[5]);
    cout << "ok" << lf;
}
