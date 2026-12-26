#include "base.h"
#include "pattern/greedy_eval_0.inc"
#include "pattern/greedy_eval_1.inc"
Orie gen(ll seed)
{
    Rng r;
    r.seed(seed * 1000003 + 12345);
    rep(i, 10) r.next();
    Orie p;
    p.n = 100;
    p.sx = p.sy = 500;
    p.lim = 2000;
    rep(i, p.n) p.x.pub(r.rnd(0, 1000)), p.y.pub(r.rnd(0, 1000)), p.v.pub(r.rnd(1, 101));
    return p;
}
bool valid(const Orie &p, const Walk &w)
{
    vb seen(p.n);
    double cx = p.sx, cy = p.sy, d = 0;
    ll s = 0;
    for (ll i : w.ord)
    {
        if (i < 0 || i >= p.n || seen[i])
            return false;
        seen[i] = true;
        d += p.dist(cx, cy, i);
        cx = p.x[i], cy = p.y[i];
        s += p.v[i];
    }
    return d <= p.lim + 1e-6 && s == w.score && abs(d - w.used) < 1e-6;
}
int main()
{
    ll a = 0, b = 0, c = 0, d = 0;
    rep(sd, 20)
    {
        Orie p = gen(sd);
        Walk w0 = greedy(p, [&](const Walk &w, ll i) { return ev_val(p, w, i); });
        Walk w1 = greedy(p, [&](const Walk &w, ll i) { return ev_near(p, w, i); });
        Walk w2 = greedy(p, [&](const Walk &w, ll i) { return ev_ratio(p, w, i); });
        Walk w3 = greedy(p, [&](const Walk &w, ll i) { return ev_dens(p, w, i, 0.1, 100); });
        for (auto *w : {&w0, &w1, &w2, &w3})
        {
            if (!valid(p, *w))
            {
                cout << "NG valid " << sd << endl;
                return 1;
            }
            rep(i, p.n) if (w->can(p, i))
            {
                cout << "NG not finished " << sd << endl;
                return 1;
            }
        }
        a += w0.score, b += w1.score, c += w2.score, d += w3.score;
    }
    if (!(a < b && b < c))
    {
        cout << "NG order " << a << " " << b << " " << c << " " << d << endl;
        return 1;
    }
    cout << "ok greedy_eval " << a << " " << b << " " << c << " " << d << lf;
}
