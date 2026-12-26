#include "base.h"

struct Rect
{
    ll x1, y1, x2, y2;
};

struct RectSA
{
    ll n, w;
    vector<ll> px, py, r;
    vector<Rect> b;
    double cost = 0;
    ll pe = 80, pm = 15;
    double d0, d1;
    RectSA(ll w_, vector<ll> px_, vector<ll> py_, vector<ll> r_) : n(px_.size()), w(w_), px(px_), py(py_), r(r_), b(n), d0(w_ / 10.0), d1(w_ / 1000.0)
    {
        rep(i, n) b[i] = {px[i], py[i], px[i] + 1, py[i] + 1};
    }
    bool hit(const Rect& p, const Rect& q) const
    {
        return p.x1 < q.x2 && q.x1 < p.x2 && p.y1 < q.y2 && q.y1 < p.y2;
    }
    bool inside(ll i, const Rect& t) const
    {
        return 0 <= t.x1 && t.x2 <= w && 0 <= t.y1 && t.y2 <= w && t.x1 <= px[i] && px[i] < t.x2 && t.y1 <= py[i] && py[i] < t.y2;
    }
    bool over(ll i, const Rect& t) const
    {
        rep(j, n) if (j != i && hit(t, b[j])) return true;
        return false;
    }
    double val(ll i, const Rect& t) const
    {
        double s = (double)(t.x2 - t.x1) * (t.y2 - t.y1);
        double q = 1 - min(s, (double)r[i]) / max(s, (double)r[i]);
        return q * q;
    }
    double full() const
    {
        double c = 0;
        rep(i, n) c += val(i, b[i]);
        return c;
    }
    ll anneal(double tl, double t0, double t1, ll mi)
    {
        cost = full();
        vector<Rect> bb = b;
        double bc = cost;
        double st = timer.ms(), T = t0;
        ll dm = 1;
        ll it = 0;
        vll id(n);
        vector<Rect> ns(n);
        for (;; it++)
        {
            if ((it & 255) == 0)
            {
                if (cost < bc)
                {
                    bc = cost;
                    bb = b;
                }
                double p = mi ? (double)it / mi : (timer.ms() - st) / (tl - st);
                if (p >= 1)
                    break;
                T = t0 * pow(t1 / t0, p);
                dm = max(1LL, (ll)(d0 + (d1 - d0) * p));
            }
            ll i = rng.rnd(n);
            Rect t = b[i];
            ll ty = rng.rnd(100);
            if (ty < pe + pm)
            {
                ll u = rng.rnd(1, dm + 1);
                if (rng.rnd(2))
                    u = -u;
                ll k = rng.rnd(4);
                if (ty >= pe)
                {
                    if (k < 2)
                        t.x1 += u, t.x2 += u;
                    else
                        t.y1 += u, t.y2 += u;
                }
                else if (k == 0)
                    t.x1 += u;
                else if (k == 1)
                    t.y1 += u;
                else if (k == 2)
                    t.x2 += u;
                else
                    t.y2 += u;
            }
            else
            {
                double a = exp(rng.rnd01() * 2 - 1);
                ll ww = clamp((ll)round(sqrt(r[i] * a)), 1LL, w);
                ll hh = clamp(r[i] / ww, 1LL, w);
                t.x1 = rng.rnd(max(0LL, px[i] - ww + 1), min(px[i], w - ww) + 1);
                t.y1 = rng.rnd(max(0LL, py[i] - hh + 1), min(py[i], w - hh) + 1);
                t.x2 = t.x1 + ww;
                t.y2 = t.y1 + hh;
            }
            if (!inside(i, t))
                continue;
            double d = val(i, t) - val(i, b[i]);
            ll m = 0;
            if (t.x1 < b[i].x1 || t.y1 < b[i].y1 || t.x2 > b[i].x2 || t.y2 > b[i].y2)
            {
                bool ng = false;
                rep(j, n)
                {
                    if (j == i || !hit(t, b[j]))
                        continue;
                    Rect s = b[j];
                    ll ba = 0;
                    auto f = [&](Rect c) {
                        ll ar = (c.x2 - c.x1) * (c.y2 - c.y1);
                        if (ar > ba)
                            ba = ar, s = c;
                    };
                    const Rect& o = b[j];
                    if (px[j] < t.x1)
                        f({o.x1, o.y1, t.x1, o.y2});
                    if (px[j] >= t.x2)
                        f({t.x2, o.y1, o.x2, o.y2});
                    if (py[j] < t.y1)
                        f({o.x1, o.y1, o.x2, t.y1});
                    if (py[j] >= t.y2)
                        f({o.x1, t.y2, o.x2, o.y2});
                    if (ba == 0)
                    {
                        ng = true;
                        break;
                    }
                    d += val(j, s) - val(j, o);
                    id[m] = j;
                    ns[m] = s;
                    m++;
                }
                if (ng)
                    continue;
            }
            if (d <= 0 || rng.rnd01() < exp(-d / T))
            {
                b[i] = t;
                rep(q, m) b[id[q]] = ns[q];
                cost += d;
            }
        }
        b = bb;
        cost = bc;
        return it;
    }
};

double par(const char* name, double v)
{
    const char* s = getenv(name);
    return s ? atof(s) : v;
}

int main()
{
    double tl = par("TL", 4800);
    ll n;
    cin >> n;
    vll x(n), y(n), r(n);
    rep(i, n) cin >> x[i] >> y[i] >> r[i];
    RectSA sa(10000, x, y, r);
    sa.pe = (ll)par("PE", 80);
    sa.pm = (ll)par("PM", 15);
    ll it = sa.anneal(tl, par("T0", 0.1), par("T1", 0.001), (ll)par("MI", 0));
    cerr << "iter = " << it << lf;
    cerr << "Score = " << (ll)round(1e9 * (1 - sa.full() / n)) << lf;
    rep(i, n) cout << sa.b[i].x1 << " " << sa.b[i].y1 << " " << sa.b[i].x2 << " " << sa.b[i].y2 << lf;
}
