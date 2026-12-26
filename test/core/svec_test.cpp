#include "core/svec.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 500)
    {
        SVec<ll, 16> a;
        vll b;
        rep(q, 300)
        {
            ll op = rng.rnd(8), x = rng.rnd(100);
            if (op <= 1 && !a.full())
            {
                a.push_back(x);
                b.push_back(x);
            }
            else if (op == 2 && !a.empty())
            {
                if (a.back() != b.back()) fail("back");
                a.pop_back();
                b.pop_back();
            }
            else if (op == 3 && !a.empty())
            {
                ll i = rng.rnd(a.size());
                a.erase(i);
                b.erase(b.begin() + i);
            }
            else if (op == 4 && !a.empty())
            {
                ll i = rng.rnd(a.size());
                a.erase_fast(i);
                b[i] = b.back();
                b.pop_back();
            }
            else if (op == 5 && !a.full())
            {
                ll i = rng.rnd(a.size() + 1);
                a.insert(i, x);
                b.insert(b.begin() + i, x);
            }
            else if (op == 6 && rng.rnd(20) == 0)
            {
                ll m = rng.rnd(17);
                a.resize(m, x);
                b.resize(m, x);
            }
            else if (op == 7 && rng.rnd(30) == 0)
            {
                a.clear();
                b.clear();
            }
            if (a.size() != (ll)b.size() || a.empty() != b.empty() || a.full() != (b.size() == 16)) fail("size");
            rep(i, a.size()) if (a[i] != b[i]) fail("item");
            ll s = 0, t = 0;
            for (ll y : a) s += y;
            for (ll y : b) t += y;
            if (s != t) fail("iter");
            SVec<ll, 16> c = a;
            if (c.size() != a.size()) fail("copy");
            rep(i, c.size()) if (c[i] != b[i]) fail("copy item");
        }
    }
    cout << "ok" << endl;
}
