#include "core/stamp.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 200)
    {
        ll n = rng.rnd(1, 30);
        Stamp s(n);
        StampArr<ll> a(n, -1);
        vector<bool> b(n, false);
        vll c(n, -1);
        if (it % 7 == 0) s.now = a.now = INT_MAX - 5;
        rep(q, 500)
        {
            ll op = rng.rnd(8), i = rng.rnd(n);
            if (op == 0)
            {
                s.set(i);
                b[i] = true;
            }
            else if (op == 1)
            {
                bool r = s.visit(i);
                if (r == b[i]) fail("visit");
                b[i] = true;
            }
            else if (op == 2)
            {
                s.unset(i);
                b[i] = false;
            }
            else if (op == 3)
            {
                ll x = rng.rnd(100);
                a.set(i, x);
                c[i] = x;
            }
            else if (op == 4)
            {
                a.ref(i) += 5;
                c[i] += 5;
            }
            else if (op == 5 && rng.rnd(10) == 0)
            {
                s.clear();
                b.assign(n, false);
            }
            else if (op == 6 && rng.rnd(10) == 0)
            {
                a.clear();
                c.assign(n, -1);
            }
            rep(j, n)
            {
                if (s.has(j) != b[j]) fail("has");
                if (a.get(j) != c[j]) fail("get");
            }
        }
    }
    cout << "ok" << endl;
}
