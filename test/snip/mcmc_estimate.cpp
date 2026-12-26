#include "base.h"
#include "prob/linreg.h"
#include "prob/normal.h"
#include "pattern/mcmc_estimate_0.inc"

struct Res
{
    double a[4] = {0, 0, 0, 0}, e[4] = {0, 0, 0, 0}, ms[4] = {0, 0, 0, 0};
};

double energy(const Est &es, const vll &x)
{
    double e = 0;
    rep(j, es.ids.size())
    {
        ll p = 0;
        for (ll i : es.ids[j]) p += x[i];
        e += (double)(p - es.y[j]) * (p - es.y[j]) / (2 * es.sd * es.sd);
    }
    return e;
}

void trial(ll n, ll kv, ll m, double sd, ll it, Res &rs, ll t)
{
    vll tr(n);
    rep(i, n) tr[i] = rng.rnd(kv);
    Est es(n, kv, sd);
    LinReg lr(n);
    rep(k, m)
    {
        vll s;
        rep(i, n) if (rng.rnd(2)) s.pub(i);
        if (s.empty()) s.pub(rng.rnd(n));
        double v = 0;
        for (ll i : s) v += tr[i];
        ll yv = llround(nrand(v, sd));
        es.add(s, yv);
        lr.add_ids(s, yv);
    }
    double t0 = timer.ms();
    double ps = sqrt((kv * kv - 1) / 12.0);
    vector<double> w = lr.solve(sd * sd / (ps * ps), vector<double>(n, (kv - 1) / 2.0));
    vll g0(n);
    rep(i, n) g0[i] = clamp(llround(w[i]), 0LL, kv - 1);
    double t1 = timer.ms();
    vll g1 = es.fit(it);
    double e1 = energy(es, g1);
    rep(j, es.r.size())
    {
        ll p = 0;
        for (ll i : es.ids[j]) p += es.x[i];
        assert(es.r[j] == p - es.y[j]);
    }
    rep(i, n) assert(0 <= es.x[i] && es.x[i] < kv);
    double t2 = timer.ms();
    vector<vector<double>> f = es.sample(it / 5, 200, it * 4 / 5 / 200);
    vll g2 = mode_of(f);
    double t3 = timer.ms();
    vll g3(n);
    rep(i, n)
    {
        double mv = 0, sm = 0;
        rep(v, kv) mv += f[i][v] * v, sm += f[i][v];
        assert(abs(sm - 1) < 1e-9);
        g3[i] = llround(mv);
    }
    vll *gs[4] = {&g0, &g1, &g2, &g3};
    double tm[4] = {t1 - t0, t2 - t1, t3 - t2, t3 - t2};
    rep(c, 4)
    {
        rep(i, n) rs.a[c] += (double)((*gs[c])[i] == tr[i]) / n / t, rs.e[c] += (double)abs((*gs[c])[i] - tr[i]) / n / t;
        rs.ms[c] += tm[c] / t;
    }
    if (sd < 1e-3 + 0.5 && m >= 2 * n) assert(e1 <= energy(es, tr) + 1e-9 || it < 50000);
}

int main(int argc, char **argv)
{
    ll t = argc > 1 ? atoll(argv[1]) : 6;
    ll it = argc > 2 ? atoll(argv[2]) : 60000;
    {
        Res rs;
        rep(k, t) trial(30, 10, 60, 2, it, rs, t);
        if (argc > 1) cout << "check " << rs.a[0] << " " << rs.a[1] << " " << rs.a[2] << lf;
        assert(rs.a[2] > 0.5 && rs.a[1] > 0.4);
    }
    if (argc > 3)
    {
        for (double sd : {0.5, 1.0})
            for (ll m : {8, 12, 16, 24, 36})
            {
                Res rs;
                rep(k, t) trial(30, 2, m, sd, it, rs, t);
                cout << "kv=2 sd=" << sd << " m=" << m;
                const char *nm[4] = {"linreg", "fit", "mode", "mean"};
                rep(c, 4) cout << " | " << nm[c] << " acc " << 100 * rs.a[c] << "% err " << rs.e[c] << " ms " << rs.ms[c];
                cout << lf;
            }
    }
    else if (argc > 1)
    {
        for (double sd : {1.0, 2.0, 4.0})
            for (ll m : {20, 40, 80, 160})
            {
                Res rs;
                rep(k, t) trial(30, 10, m, sd, it, rs, t);
                cout << "sd=" << sd << " m=" << m;
                const char *nm[4] = {"linreg", "fit", "mode", "mean"};
                rep(c, 4) cout << " | " << nm[c] << " acc " << 100 * rs.a[c] << "% err " << rs.e[c] << " ms " << rs.ms[c];
                cout << lf;
            }
    }
    cout << "ok" << lf;
}
