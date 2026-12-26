#include "base.h"
#include "pattern/partial_dp_0.inc"
#include "pattern/partial_dp_1.inc"
#include "pattern/partial_dp_2.inc"

ll next_fit(const vll &w, const vll &h, const vll &ord, ll W)
{
    ll tot = 0, sw = 0, mh = 0;
    for (ll v : ord)
    {
        if (sw + w[v] > W)
        {
            tot += mh;
            sw = 0;
            mh = 0;
        }
        sw += w[v];
        chmax(mh, h[v]);
    }
    return tot + mh;
}

ll brute(const vll &w, const vll &h, const vll &ord, ll W)
{
    ll n = ord.size(), best = INF;
    rep(m, 1LL << (n - 1))
    {
        ll tot = 0, sw = 0, mh = 0;
        bool ok = true;
        rep(i, n)
        {
            sw += w[ord[i]];
            chmax(mh, h[ord[i]]);
            if (sw > W)
                ok = false;
            if (i == n - 1 || (m >> i & 1))
            {
                tot += mh;
                sw = 0;
                mh = 0;
            }
        }
        if (ok)
            chmin(best, tot);
    }
    return best;
}

vll climb_nf(const vll &w, const vll &h, ll W, ll iters)
{
    ll n = w.size();
    vll ord(n);
    iota(all(ord), 0LL);
    sort(all(ord), [&](ll a, ll b) { return h[a] > h[b]; });
    ll cur = next_fit(w, h, ord, W);
    rep(it, iters)
    {
        ll a = rng.rnd(n), b = rng.rnd(n);
        if (a == b)
            continue;
        swap(ord[a], ord[b]);
        ll nx = next_fit(w, h, ord, W);
        if (nx <= cur)
            cur = nx;
        else
            swap(ord[a], ord[b]);
    }
    return ord;
}

int main()
{
    rng.seed(20261225);
    rep(it, 300)
    {
        ll n = 1 + rng.rnd(11), W = 300 + rng.rnd(700);
        vll w(n), h(n), ord(n);
        rep(i, n) w[i] = rng.rnd(50, min(W, 400LL) + 1), h[i] = rng.rnd(50, 401);
        iota(all(ord), 0LL);
        rep(i, n) swap(ord[i], ord[rng.rnd(i, n)]);
        ShelfDp sd{W, w, h};
        ll got = sd.calc(ord), want = brute(w, h, ord, W);
        if (got != want || got > next_fit(w, h, ord, W))
        {
            cout << "NG dp " << it << " " << got << " " << want << endl;
            return 1;
        }
        vll c = sd.cuts(n);
        ll tot = 0;
        bool ok = !c.empty() && c[0] == 0;
        rep(s, c.size())
        {
            ll l = c[s], r = s + 1 < (ll)c.size() ? c[s + 1] : n, sw = 0, mh = 0;
            if (l >= r)
                ok = false;
            rep(i, l, r) sw += w[ord[i]], chmax(mh, h[ord[i]]);
            if (sw > W)
                ok = false;
            tot += mh;
        }
        if (!ok || tot != got)
        {
            cout << "NG cuts " << it << endl;
            return 1;
        }
    }
    ll s0 = 0, s1 = 0, s2 = 0;
    rep(cs, 6)
    {
        ll n = 100, W = 1000;
        vll w(n), h(n);
        rep(i, n) w[i] = rng.rnd(50, 401), h[i] = rng.rnd(50, 401);
        vll o0(n);
        iota(all(o0), 0LL);
        sort(all(o0), [&](ll a, ll b) { return h[a] > h[b]; });
        ShelfDp sd{W, w, h};
        vll o1 = climb_nf(w, h, W, 20000);
        vll o2 = shelf_climb(sd, 20000);
        ull st = rng.x;
        vll o3 = shelf_climb(sd, 3000);
        rng.x = st;
        vll o4 = shelf_climb_inc(sd, 3000);
        if (o3 != o4)
        {
            cout << "NG inc " << cs << endl;
            return 1;
        }
        vll cc = sd.cuts(n);
        ll tt = 0;
        rep(s, cc.size())
        {
            ll l = cc[s], r = s + 1 < (ll)cc.size() ? cc[s + 1] : n, sw = 0, mh = 0;
            rep(i, l, r) sw += w[o4[i]], chmax(mh, h[o4[i]]);
            if (sw > W || l >= r)
            {
                cout << "NG inc cuts " << cs << endl;
                return 1;
            }
            tt += mh;
        }
        if (tt != sd.dp[n])
        {
            cout << "NG inc val " << cs << endl;
            return 1;
        }
        vll chk = o2;
        sort(all(chk));
        rep(i, n) if (chk[i] != i)
        {
            cout << "NG perm" << endl;
            return 1;
        }
        ll v0 = next_fit(w, h, o0, W), v1 = next_fit(w, h, o1, W), v2 = sd.calc(o2);
        if (sd.calc(o0) > v0 || v2 > sd.calc(o0))
        {
            cout << "NG climb " << cs << endl;
            return 1;
        }
        s0 += v0, s1 += v1, s2 += v2;
    }
    if (!(s2 * 100 <= s1 * 101 && s1 <= s0))
    {
        cout << "NG avg " << s0 << " " << s1 << " " << s2 << endl;
        return 1;
    }
    cout << "ok partial_dp " << s0 / 6 << " " << s1 / 6 << " " << s2 / 6 << lf;
}
