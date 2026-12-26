#include "base.h"
#include "pattern/geom_basic_0.inc"
bool t1(ll n, ll S, ll R, vll X, vll Y)
{
#include "pattern/geom_basic_1.inc"
    vll out;
    rep(step, 300)
    {
        if (step % 3 == 0) mv(rng.rnd(n), rng.rnd(S), rng.rnd(S));
        ll x = rng.rnd(S), y = rng.rnd(S);
        if (step % 5 == 0)
        {
            ll i = rng.rnd(n);
            x = X[i], y = Y[i];
        }
        near(x, y, out);
        sort(out.begin(), out.end());
        vll ex;
        rep(j, n) if (d2(X[j], Y[j], x, y) <= R * R) ex.pub(j);
        if (out != ex) return false;
    }
    return true;
}
int main()
{
    rng.seed(1225);
    rep(tc, 20000)
    {
        ll M = tc % 2 ? 6 : 12;
        auto rc = [&]()
        {
            ll a = rng.rnd(M), b = rng.rnd(a + 1, M + 1), c = rng.rnd(M), e = rng.rnd(c + 1, M + 1);
            return Rc{a, c, b, e};
        };
        Rc p = rc(), q = rc();
        ll cnt = 0, inq = 0;
        rep(x, M) rep(y, M)
        {
            bool a = in(p, x, y), b = in(q, x, y);
            if (a != (p.x1 <= x && x < p.x2 && p.y1 <= y && y < p.y2)) return cout << "NG in" << endl, 1;
            cnt += a && b, inq += b;
        }
        if (common(p, q) != cnt || hit(p, q) != (cnt > 0)) return cout << "NG hit" << endl, 1;
        if (cover(p, q) != (cnt == inq) || area(q) != inq) return cout << "NG cover" << endl, 1;
    }
    rep(tc, 20000)
    {
        ll M = tc % 2 ? 3 : 7;
        ll v[8];
        rep(i, 8) v[i] = rng.rnd(M);
        bool got = seg_hit(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
        double best = 1e18;
        rep(k, 61)
        {
            double t = k / 60.0, px = v[0] + (v[2] - v[0]) * t, py = v[1] + (v[3] - v[1]) * t;
            chmin(best, seg_dist(v[4], v[5], v[6], v[7], px, py));
        }
        bool ex = best < 1e-9;
        {
            ll a = v[2] - v[0], b = v[3] - v[1], c = v[6] - v[4], e = v[7] - v[5];
            ll den = a * e - b * c;
            if (den != 0)
            {
                double t = ((v[4] - v[0]) * e - (v[5] - v[1]) * c) / (double)den, u = ((v[4] - v[0]) * b - (v[5] - v[1]) * a) / (double)den;
                ex = t >= -1e-12 && t <= 1 + 1e-12 && u >= -1e-12 && u <= 1 + 1e-12;
            }
        }
        if (got != ex) return cout << "NG seg " << tc << " " << best << endl, 1;
    }
    if (man(1, 2, 4, -2) != 7 || d2(1, 2, 4, -2) != 25 || cross(0, 0, 1, 0, 0, 1) <= 0) return cout << "NG dist" << endl, 1;
    if (abs(seg_dist(0, 0, 10, 0, 5, 3) - 3) > 1e-9 || abs(seg_dist(0, 0, 10, 0, 13, 4) - 5) > 1e-9 || abs(seg_dist(2, 2, 2, 2, 5, 6) - 5) > 1e-9) return cout << "NG segdist" << endl, 1;
    rep(tc, 30)
    {
        ll n = rng.rnd(1, 200), S = rng.rnd(10, 300), R = rng.rnd(1, 40);
        vll X(n), Y(n);
        rep(i, n) X[i] = rng.rnd(S), Y[i] = rng.rnd(S);
        if (!t1(n, S, R, X, Y)) return cout << "NG near" << endl, 1;
    }
    cout << "ok" << endl;
    return 0;
}
