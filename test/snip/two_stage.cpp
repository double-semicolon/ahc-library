#include "base.h"
#include "pattern/two_stage_0.inc"
#include "pattern/two_stage_1.inc"
#include "pattern/two_stage_2.inc"

vvll one_stage(const vector<Pt> &p, Pt dep, ll k)
{
    ll n = p.size();
    vb used(n);
    vvll g(k);
    vector<double> len(k, 0);
    vector<Pt> cur(k, dep);
    rep(t, n)
    {
        ll c = minel(len) - len.begin();
        ll b = -1;
        rep(i, n) if (!used[i] && (b < 0 || dis(cur[c], p[i]) < dis(cur[c], p[b]))) b = i;
        used[b] = true;
        len[c] += dis(cur[c], p[b]);
        cur[c] = p[b];
        g[c].pub(b);
    }
    return g;
}

bool valid(const vvll &g, ll n, ll k)
{
    if ((ll)g.size() != k)
        return false;
    vll cnt(n);
    for (auto &r : g)
        for (ll v : r)
        {
            if (v < 0 || v >= n)
                return false;
            cnt[v]++;
        }
    rep(i, n) if (cnt[i] != 1) return false;
    return true;
}

int main()
{
    double s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0;
    ll cases = 8;
    rep(sd, cases)
    {
        rng.seed(1000 + sd * 7919);
        rep(w, 10) rng.next();
        ll n = sd == 0 ? 500 : 60 + rng.rnd(200), k = sd == 0 ? 5 : 2 + rng.rnd(5);
        Pt dep{500, 500};
        vector<Pt> p(n);
        rep(i, n) p[i] = {rng.rnd(0, 1001), rng.rnd(0, 1001)};
        vvll a = one_stage(p, dep, k);
        vvll b = split_angle(p, dep, k, 0);
        rep(c, k) b[c] = nn_order(p, dep, b[c]);
        vvll c2 = solve_two_stage(p, dep, k, 0);
        vvll d = solve_multi(p, dep, k, 1, 3);
        vvll e = solve_multi(p, dep, k, 4, 3);
        if (!valid(a, n, k) || !valid(b, n, k) || !valid(c2, n, k) || !valid(d, n, k) || !valid(e, n, k))
        {
            cout << "NG valid " << sd << endl;
            return 1;
        }
        rep(c, k) if (route_len(p, dep, c2[c]) > route_len(p, dep, b[c]) + 1e-6)
        {
            cout << "NG 2opt " << sd << endl;
            return 1;
        }
        double va = max_len(p, dep, a), vb2 = max_len(p, dep, b), vc = max_len(p, dep, c2), vd = max_len(p, dep, d), ve = max_len(p, dep, e);
        if (vd > vc + 1e-6 || ve > vd + 1e-6)
        {
            cout << "NG mono " << sd << " " << vc << " " << vd << " " << ve << endl;
            return 1;
        }
        vvll f = c2;
        rebalance(p, dep, f);
        if (!valid(f, n, k) || max_len(p, dep, f) > vc + 1e-6)
        {
            cout << "NG rebalance " << sd << endl;
            return 1;
        }
        vvll km = split_kmeans(p, k, 20);
        if (!valid(km, n, k))
        {
            cout << "NG kmeans " << sd << endl;
            return 1;
        }
        rep(c, k)
        {
            km[c] = nn_order(p, dep, km[c]);
            two_opt(p, dep, km[c]);
        }
        double vk = max_len(p, dep, km);
        rebalance(p, dep, km);
        if (!valid(km, n, k) || max_len(p, dep, km) > vk + 1e-6)
        {
            cout << "NG kmeans rebalance " << sd << endl;
            return 1;
        }
        s1 += va, s2 += vb2, s3 += vc, s4 += vd, s5 += ve;
    }
    if (!(s3 <= s2 && s3 <= s1 && s4 <= s3 && s5 <= s4))
    {
        cout << "NG avg " << s1 / cases << " " << s2 / cases << " " << s3 / cases << " " << s4 / cases << " " << s5 / cases << endl;
        return 1;
    }
    cout << "ok two_stage " << s1 / cases << " " << s2 / cases << " " << s3 / cases << " " << s4 / cases << " " << s5 / cases << lf;
}
