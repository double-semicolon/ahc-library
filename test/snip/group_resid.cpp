#include "base.h"
#include "pattern/group_resid_0.inc"

vector<double> gauss(vector<vector<double>> m, vector<double> b)
{
    ll n = b.size();
    rep(i, n)
    {
        ll q = i;
        for (ll k = i + 1; k < n; k++)
            if (abs(m[k][i]) > abs(m[q][i])) q = k;
        swap(m[i], m[q]);
        swap(b[i], b[q]);
        rep(k, n)
        {
            if (k == i) continue;
            double f = m[k][i] / m[i][i];
            rep(j, n) m[k][j] -= f * m[i][j];
            b[k] -= f * b[i];
        }
    }
    rep(i, n) b[i] /= m[i][i];
    return b;
}

int main(int argc, char **argv)
{
    mt19937_64 mt(12345);
    auto ri = [&](ll x) { return (ll)(mt() % x); };
    normal_distribution<double> nd(0, 1);
    {
        ll g = 4, n = 20, q = 30;
        double la = 0.3, lb = 2.0, p0 = 50;
        vll gid(n);
        rep(i, n) gid[i] = i % g;
        GR x(g, n, gid, la, lb, p0);
        vector<vector<double>> m(g + n, vector<double>(g + n, 0));
        vector<double> b(g + n, 0);
        rep(j, g) m[j][j] += la, b[j] += la * p0;
        rep(i, n) m[g + i][g + i] += lb;
        rep(k, q)
        {
            vll ids;
            ll len = 3 + ri(6);
            rep(t, len) ids.push_back(ri(n));
            double y = 50 * len + 30 * nd(mt);
            vector<double> c(g + n, 0);
            for (ll i : ids) c[gid[i]]++, c[g + i]++;
            rep(u, g + n) rep(v, g + n) m[u][v] += c[u] * c[v];
            rep(u, g + n) b[u] += c[u] * y;
            x.add(ids, y);
            if (k == 10) x.run(3);
        }
        vector<double> e = gauss(m, b);
        x.run(5000);
        double mx = 0;
        rep(i, n) mx = max(mx, abs(x.val(i) - (e[gid[i]] + e[g + i])));
        rep(j, g) mx = max(mx, abs(x.a[j] - e[j]));
        if (argc > 1) cout << "max diff to exact " << mx << lf;
        assert(mx < 1e-6);
    }
    {
        ll g = 6, n = 60;
        double sn = 200, sv = 2500, sdv = 300, p0 = 5000;
        vector<ll> ms = {10, 40, 160, 640};
        vector<double> er(ms.size(), 0), e0(ms.size(), 0);
        ll T = 10;
        rep(it, T)
        {
            vll gid(n);
            rep(i, n) gid[i] = i % g;
            vector<double> ga(g), tr(n);
            rep(j, g) ga[j] = p0 + sv * (2.0 * (mt() % 10001) / 10000 - 1);
            rep(i, n) tr[i] = ga[gid[i]] + sdv * nd(mt);
            double va = sv * sv / 3;
            GR x(g, n, gid, sn * sn / va, sn * sn / (sdv * sdv), p0);
            GR z(g, n, gid, sn * sn / va, 1e18, p0);
            ll c = 0;
            rep(w, ms.size())
            {
                while (c < ms[w])
                {
                    vll ids;
                    rep(t, 8) ids.push_back(ri(n));
                    double y = sn * nd(mt);
                    for (ll i : ids) y += tr[i];
                    x.add(ids, y);
                    z.add(ids, y);
                    c++;
                }
                x.run(300);
                z.run(300);
                rep(i, n) er[w] += abs(x.val(i) - tr[i]) / n / T, e0[w] += abs(z.val(i) - tr[i]) / n / T;
            }
        }
        rep(w, ms.size())
        {
            if (argc > 1) cout << "obs " << ms[w] << " err " << er[w] << " group only " << e0[w] << lf;
            if (w) assert(er[w] < er[w - 1]);
        }
        assert(er.back() < e0.back());
    }
    cout << "ok" << lf;
    return 0;
}
