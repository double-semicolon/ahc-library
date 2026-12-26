#include "base.h"
#include "guide/tune_0.inc"
#include "guide/analysis_0.inc"

int main(int argc, char **)
{
    assert(par("NO_SUCH_PARAM_XYZ", 2.5) == 2.5);
    ll n = 200, it = argc > 1 ? 2000000 : 200000;
    vll a(n);
    rep(i, n) a[i] = rng.rnd(100000);
    auto cost = [&]() {
        ll s = 0;
        rep(i, n - 1) s += abs(a[i] - a[i + 1]);
        return s;
    };
    auto edge = [&](ll i) { return i < 0 || i + 1 >= n ? 0 : abs(a[i] - a[i + 1]); };
    Stat st;
    ll SW = st.add("swap"), RV = st.add("rev");
    ll cur = cost(), best = cur, first = cur;
    double t0 = par("T0", 2000), t1 = par("T1", 20);
    rep(k, it)
    {
        double prog = (double)k / it, t = t0 * pow(t1 / t0, prog);
        ll id = rng.rnd(100) < 50 ? SW : RV;
        ll l = rng.rnd(n), r = rng.rnd(n);
        if (l == r)
            continue;
        if (l > r)
            swap(l, r);
        ll dl = 0;
        if (id == SW)
        {
            dl -= edge(l - 1) + edge(l) + edge(r - 1) + edge(r);
            if (r == l + 1)
                dl += edge(l);
            swap(a[l], a[r]);
            dl += edge(l - 1) + edge(l) + edge(r - 1) + edge(r);
            if (r == l + 1)
                dl -= edge(l);
        }
        else
        {
            dl -= edge(l - 1) + edge(r);
            reverse(a.begin() + l, a.begin() + r + 1);
            dl += edge(l - 1) + edge(r);
        }
        bool acc = dl <= 0 || rng.rnd01() < exp(-dl / t), upd = false;
        if (acc)
        {
            cur += dl;
            if (cur < best)
                best = cur, upd = true;
        }
        else if (id == SW)
            swap(a[l], a[r]);
        else
            reverse(a.begin() + l, a.begin() + r + 1);
#ifndef NOREC
        st.rec(id, acc, upd, prog);
        if (argc > 2 && (k & 255) == 0)
            st.trace(timer.ms(), cur, best);
#else
        (void)upd;
#endif
    }
    assert(cur == cost());
    assert(best < first / 10);
#ifndef NOREC
    ll tot = st.tr[SW] + st.tr[RV];
    assert(tot > it * 0.98 && tot <= it);
    assert(st.ac[SW] <= st.tr[SW] && st.up[RV] <= st.ac[RV]);
    ll sp = 0;
    rep(i, 10) sp += st.pt[i];
    assert(sp == tot);
#endif
    if (argc > 1)
    {
        st.show(timer.ms());
        cerr << "ms = " << timer.ms() << lf;
        cerr << "Score = " << best << lf;
    }
    cout << "ok" << lf;
    return 0;
}
