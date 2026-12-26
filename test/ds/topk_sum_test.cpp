#include "ds/topk_sum.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ll naive(vll a, ll k)
{
    sort(a.rbegin(), a.rend());
    ll s = 0;
    rep(i, min<ll>(k, a.size())) s += a[i];
    return s;
}

int main()
{
    rep(it, 3000)
    {
        ll k = rng.rnd(0, 8), V = rng.rnd(1, 12);
        bool neg = it % 3 == 0;
        TopKSum tk(k);
        TopKTable tb(V, k);
        vll a;
        rep(q, 150)
        {
            ll t = rng.rnd(10);
            if (t < 4)
            {
                ll x = rng.rnd(V);
                a.push_back(neg ? x - V / 2 : x);
                tk.add(a.back());
                if (!neg) tb.add(x);
            }
            else if (t < 7)
            {
                if (!a.empty())
                {
                    ll i = rng.rnd(a.size());
                    if (!tk.del(a[i])) fail("del");
                    if (!neg) tb.del(a[i]);
                    a.erase(a.begin() + i);
                }
            }
            else if (t < 8)
            {
                if (!a.empty())
                {
                    ll i = rng.rnd(a.size()), x = rng.rnd(V);
                    ll y = neg ? x - V / 2 : x;
                    tk.change(a[i], y);
                    if (!neg) tb.change(a[i], y);
                    a[i] = y;
                }
            }
            else if (t < 9)
            {
                k = rng.rnd(0, 8);
                tk.set_k(k);
                tb.k = k;
            }
            else
            {
                ll x = rng.rnd(-20, 30);
                bool has = find(a.begin(), a.end(), x) != a.end();
                if (!has)
                {
                    if (tk.del(x)) fail("del missing");
                }
            }
            ll want = naive(a, k);
            if (tk.get() != want) fail("topk get");
            if (tk.size() != (ll)a.size()) fail("size");
            if ((ll)tk.hi.size() != min<ll>(k, a.size())) fail("hi size");
            if (!neg)
            {
                if (tb.get() != want) fail("table get");
                rep(kk, 10) if (tb.get(kk) != naive(a, kk)) fail("table get kk");
            }
            if (k > 0 && (ll)a.size() >= k)
            {
                vll b = a;
                sort(b.rbegin(), b.rend());
                if (tk.border() != b[k - 1]) fail("border");
            }
        }
        tk.clear();
        if (tk.get() != 0 || tk.size() != 0) fail("clear");
    }
    cout << "ok" << endl;
}
