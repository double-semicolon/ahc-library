#include "base.h"
#include "pattern/greedy_random_0.inc"
#include "pattern/greedy_random_1.inc"
#include "pattern/greedy_random_2.inc"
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
    return d <= p.lim + 1e-6 && s == w.score;
}
int main()
{
    ll a = 0, b = 0, c = 0;
    rep(sd, 10)
    {
        Orie p = gen(sd);
        auto ratio = [&](const Walk &w, ll i) { return p.v[i] / (p.dist(w.cx, w.cy, i) + 1); };
        Walk w0 = greedy(p, ratio);
        Walk w1 = greedy_noise(p, ratio, 0.3, 50, 1e18);
        Walk w2 = greedy_topk(p, ratio, 2, 50, 1e18);
        Walk w3 = greedy_noise(p, ratio, 0.3, INF, timer.ms() + 5);
        Walk w4 = greedy_topk(p, ratio, 2, INF, timer.ms() + 5);
        for (auto *w : {&w1, &w2, &w3, &w4})
            if (!valid(p, *w) || w->score < w0.score)
            {
                cout << "NG " << sd << endl;
                return 1;
            }
        a += w0.score, b += w1.score, c += w2.score;
    }
    if (b <= a)
    {
        cout << "NG no gain " << a << " " << b << endl;
        return 1;
    }
    cout << "ok greedy_random " << a << " " << b << " " << c << lf;
}
