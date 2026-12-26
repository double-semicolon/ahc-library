#include "core/index_set.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

int main()
{
    rep(it, 300)
    {
        ll n = rng.rnd(1, 30);
        IndexSet s(n);
        set<ll> t;
        if (it % 5 == 0)
        {
            s.fill();
            rep(i, n) t.insert(i);
        }
        vll cnt(n, 0);
        rep(q, 400)
        {
            ll op = rng.rnd(6), x = rng.rnd(n);
            if (op <= 1)
            {
                if (s.add(x) != t.insert(x).second) fail("add");
            }
            else if (op == 2)
            {
                if (s.del(x) != (t.erase(x) == 1)) fail("del");
            }
            else if (op == 3)
            {
                if (s.has(x) != (t.count(x) == 1)) fail("has");
            }
            else if (op == 4 && !s.empty())
            {
                ll y = s.pick();
                if (!t.count(y)) fail("pick");
                cnt[y]++;
            }
            else if (op == 5 && rng.rnd(40) == 0)
            {
                s.clear();
                t.clear();
            }
            if (s.size() != (ll)t.size() || s.empty() != t.empty()) fail("size");
            set<ll> u;
            rep(i, s.size()) u.insert(s[i]);
            if (u != t) fail("items");
            ll c = 0;
            for (ll y : s) c += t.count(y);
            if (c != (ll)t.size()) fail("iter");
        }
    }
    {
        IndexSet s(10);
        for (ll x : {1, 4, 7, 8}) s.add(x);
        vll cnt(10, 0);
        rep(i, 40000) cnt[s.pick()]++;
        rep(x, 10)
        {
            bool in = x == 1 || x == 4 || x == 7 || x == 8;
            if (in && (cnt[x] < 9400 || cnt[x] > 10600)) fail("uniform");
            if (!in && cnt[x]) fail("pick out");
        }
    }
    cout << "ok" << endl;
}
