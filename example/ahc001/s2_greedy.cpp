#include "base.h"

struct Rect
{
    ll x1, y1, x2, y2;
};

int main()
{
    ll n;
    cin >> n;
    vll x(n), y(n), r(n);
    rep(i, n) cin >> x[i] >> y[i] >> r[i];
    ll w = 10000;
    vector<Rect> b(n);
    rep(i, n) b[i] = {x[i], y[i], x[i] + 1, y[i] + 1};
    auto hit = [&](const Rect& p, const Rect& q) {
        return p.x1 < q.x2 && q.x1 < p.x2 && p.y1 < q.y2 && q.y1 < p.y2;
    };
    auto ok = [&](ll i, const Rect& t) {
        if (t.x1 < 0 || t.y1 < 0 || t.x2 > w || t.y2 > w)
            return false;
        if ((t.x2 - t.x1) * (t.y2 - t.y1) > r[i])
            return false;
        rep(j, n) if (j != i && hit(t, b[j])) return false;
        return true;
    };
    for (ll d = 1024; d >= 1; d /= 2)
    {
        bool ch = true;
        while (ch)
        {
            ch = false;
            rep(i, n) rep(k, 4)
            {
                Rect t = b[i];
                if (k == 0)
                    t.x1 -= d;
                else if (k == 1)
                    t.y1 -= d;
                else if (k == 2)
                    t.x2 += d;
                else
                    t.y2 += d;
                if (ok(i, t))
                {
                    b[i] = t;
                    ch = true;
                }
            }
        }
    }
    double p = 0;
    rep(i, n)
    {
        double s = (double)(b[i].x2 - b[i].x1) * (b[i].y2 - b[i].y1);
        double q = 1 - min(s, (double)r[i]) / max(s, (double)r[i]);
        p += 1 - q * q;
    }
    cerr << "Score = " << (ll)round(1e9 * p / n) << lf;
    rep(i, n) cout << b[i].x1 << " " << b[i].y1 << " " << b[i].x2 << " " << b[i].y2 << lf;
}
