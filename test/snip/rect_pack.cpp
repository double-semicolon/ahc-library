#include "sa/sa.h"
bool valid(ll n, ll W, const vll& w, const vll& h, const vll& r, const vll& px, const vll& py, ll H)
{
    ll mx = 0;
    rep(i, n)
    {
        ll a = r[i] ? h[i] : w[i], b = r[i] ? w[i] : h[i];
        if (px[i] < 0 || py[i] < 0 || px[i] + a > W) return false;
        chmax(mx, py[i] + b);
        rep(j, i)
        {
            ll c = r[j] ? h[j] : w[j], e = r[j] ? w[j] : h[j];
            if (px[i] < px[j] + c && px[j] < px[i] + a && py[i] < py[j] + e && py[j] < py[i] + b) return false;
        }
    }
    return mx == H;
}
tuple<ll, ll, vll, vll, vll> s0(ll n, ll W, const vll& w, const vll& h, double TL)
{
    timer.reset();
#include "pattern/rect_pack_0.inc"
    vll q(n), z(n, 0), qx(n), qy(n);
    iota(q.begin(), q.end(), 0);
    sort(q.begin(), q.end(), [&](ll a, ll b) { return h[a] > h[b]; });
    ll st = put(q, z, qx, qy);
    if (!valid(n, W, w, h, z, qx, qy, st)) st = -1;
#include "pattern/rect_pack_1.inc"
    return {st, best, br, px, py};
}
tuple<ll, ll, vll, vll, vll> s1(ll n, ll W, const vll& w, const vll& h, double TL)
{
    timer.reset();
#include "pattern/rect_pack_2.inc"
    vll q(n), z(n, 0), qx(n), qy(n);
    iota(q.begin(), q.end(), 0);
    sort(q.begin(), q.end(), [&](ll a, ll b) { return h[a] > h[b]; });
    ll st = put(q, z, qx, qy);
    if (!valid(n, W, w, h, z, qx, qy, st)) st = -1;
#include "pattern/rect_pack_1.inc"
    return {st, best, br, px, py};
}
int main()
{
    rng.seed(1225);
    rep(tc, 12)
    {
        ll n = tc < 6 ? 6 : 40, W = tc % 2 ? 30 : 60;
        vll w(n), h(n);
        ll ar = 0;
        rep(i, n) w[i] = rng.rnd(2, 21), h[i] = rng.rnd(2, 21), ar += w[i] * h[i];
        rep(k, 2)
        {
            auto [st, best, br, px, py] = k == 0 ? s0(n, W, w, h, 100) : s1(n, W, w, h, 100);
            if (st < 0) return cout << "NG start " << k << endl, 1;
            if (!valid(n, W, w, h, br, px, py, best)) return cout << "NG valid " << k << endl, 1;
            if (best > st) return cout << "NG worse " << k << " " << best << " " << st << endl, 1;
            if (best * W < ar) return cout << "NG bound " << k << endl, 1;
            cerr << n << " " << W << " " << k << " start " << st << " best " << best << " lb " << (ar + W - 1) / W << endl;
        }
    }
    cout << "ok" << endl;
    return 0;
}
