#include "base.h"
#include "pattern/pickup_delivery_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
void valid(const PD &s, const string &tag)
{
    ll n = s.path.size();
    if (n != 2 * s.k + 2 || s.path[0] != s.dep || s.path[n - 1] != s.dep)
        fail(tag + " shape");
    vll pos(2 * s.m, -1);
    rep(i, 1, n - 1)
    {
        ll v = s.path[i];
        if (v < 0 || v >= 2 * s.m || pos[v] != -1)
            fail(tag + " dup");
        pos[v] = i;
    }
    ll c = 0;
    rep(o, s.m)
    {
        bool in = pos[2 * o] != -1;
        if (in != (pos[2 * o + 1] != -1) || in != (s.use[o] != 0))
            fail(tag + " pair");
        if (in && pos[2 * o] > pos[2 * o + 1])
            fail(tag + " order");
        c += in;
    }
    if (c != s.k)
        fail(tag + " count");
    if (s.cur != s.len(s.path))
        fail(tag + " len");
}
ll brute(const PD &s)
{
    ll best = INF;
    rep(mask, 1LL << s.m)
    {
        if (popcnt(mask) != s.k)
            continue;
        vll p;
        rep(o, s.m) if (mask >> o & 1) p.pub(2 * o), p.pub(2 * o + 1);
        do
        {
            vll pos(2 * s.m, -1);
            rep(i, p.size()) pos[p[i]] = i;
            bool ok = true;
            rep(o, s.m) if (pos[2 * o] > pos[2 * o + 1]) ok = false;
            if (!ok)
                continue;
            vll q = {s.dep};
            for (ll v : p)
                q.pub(v);
            q.pub(s.dep);
            best = min(best, s.len(q));
        } while (next_permutation(p.begin(), p.end()));
    }
    return best;
}
int main()
{
    rng.seed(20261225);
    rep(it, 300)
    {
        ll m = rng.rnd(2, 8), k = rng.rnd(1, m);
        PD s(m, k);
        rep(i, 2 * m + 1) s.px[i] = rng.rnd(30), s.py[i] = rng.rnd(30);
        s.init();
        valid(s, "init");
        ll o = 0;
        while (s.use[o])
            o++;
        auto r = s.best_ins(s.path, o);
        ll n = s.path.size(), bb = INF;
        rep(gi, n - 1) rep(gj, gi, n - 1) bb = min(bb, s.len(s.put(s.path, o, gi, gj)) - s.cur);
        if (r[0] != bb || s.len(s.put(s.path, o, r[1], r[2])) - s.cur != bb)
            fail("best_ins");
        vll q = s.cut(s.put(s.path, o, r[1], r[2]), o);
        if (q != s.path)
            fail("cut");
    }
    ll hit = 0, tot = 0;
    rep(it, 120)
    {
        ll m = it % 4 == 0 ? 4 : 5, k = it % 4 == 0 ? 4 : 3;
        PD s(m, k);
        rep(i, 2 * m + 1) s.px[i] = rng.rnd(100), s.py[i] = rng.rnd(100);
        s.init();
        ll l0 = s.cur;
        s.sa(timer.ms() + 8, 20, 1);
        valid(s, "sa small");
        if (s.cur > l0)
            fail("worse than init");
        ll b = brute(s);
        if (s.cur < b)
            fail("below optimum");
        hit += s.cur == b;
        tot++;
    }
    if (hit * 2 < tot)
        fail("optimum hit " + to_string(hit) + "/" + to_string(tot));
    rep(it, 5)
    {
        ll m = it == 0 ? 12 : 40, k = it == 0 ? 12 : 10;
        PD s(m, k);
        rep(i, 2 * m + 1) s.px[i] = rng.rnd(801), s.py[i] = rng.rnd(801);
        s.init();
        valid(s, "init mid");
        ll l0 = s.cur;
        s.sa(timer.ms() + 100, 30, 1);
        valid(s, "sa mid");
        if (s.cur > l0)
            fail("worse than init mid");
    }
    PD z(3, 0);
    z.init();
    z.sa(timer.ms() + 5, 30, 1);
    if (z.cur != 0 || z.path.size() != 2)
        fail("k=0");
    cout << "ok (optimum " << hit << "/" << tot << ")" << endl;
    return 0;
}
