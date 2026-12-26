#include "core/hash_set.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

ull key(ll kind, ll range)
{
    ull x = rng.rnd(range);
    if (kind == 0) return x;
    if (kind == 1) return x << 40;
    if (kind == 2) return x * 0x9e3779b97f4a7c15ULL;
    if (kind == 3) return x * 1024;
    return ~x;
}

int main()
{
    rep(it, 400)
    {
        ll cap = rng.rnd(1, 200), kind = it % 5, range = rng.rnd(1, 2 * cap);
        HashSet hs(cap);
        HashMap<ll> hm;
        hm.init(cap);
        unordered_set<ull> us;
        unordered_map<ull, ll> um;
        if (it % 7 == 0) hs.cur = hm.cur = 0xfffffffeU;
        rep(q, 1500)
        {
            ll t = rng.rnd(20);
            ull x = key(kind, range);
            if (t == 0)
            {
                hs.clear();
                hm.clear();
                us.clear();
                um.clear();
            }
            else if (t < 4)
            {
                if (hs.erase(x) != (us.erase(x) > 0)) fail("erase");
                if (hm.erase(x) != (um.erase(x) > 0)) fail("map erase");
            }
            else if (t < 11)
            {
                if (us.count(x) || (ll)us.size() < cap)
                {
                    if (hs.insert(x) != us.insert(x).second) fail("insert");
                }
                if (um.count(x) || (ll)um.size() < cap)
                {
                    ll v = rng.rnd(-100, 100);
                    if (rng.rnd(2))
                    {
                        hm[x] = v;
                        um[x] = v;
                    }
                    else
                    {
                        hm[x] += v;
                        um[x] += v;
                    }
                }
            }
            else
            {
                if (hs.contains(x) != (us.count(x) > 0)) fail("contains");
                if (hm.contains(x) != (um.count(x) > 0)) fail("map contains");
                ll *f = hm.find(x);
                if ((f != nullptr) != (um.count(x) > 0)) fail("find");
                if (f && *f != um[x]) fail("value");
                if (f && rng.rnd(4) == 0)
                {
                    *f = q;
                    um[x] = q;
                }
            }
            if (hs.size() != (ll)us.size()) fail("size");
            if (hm.size() != (ll)um.size()) fail("map size");
        }
        for (ull x : us)
        {
            if (!hs.contains(x)) fail("lost");
        }
        ll live = 0;
        for (auto &sl : hs.a) live += sl.gen == hs.cur;
        if (live != (ll)us.size()) fail("ghost");
        vector<ull> rest(us.begin(), us.end());
        for (ull x : rest)
        {
            if (!hs.erase(x) || hs.contains(x) || hs.erase(x)) fail("erase all");
            us.erase(x);
            for (ull y : us)
            {
                if (!hs.contains(y)) fail("erase broke chain");
            }
        }
        if (hs.size() != 0) fail("erase all size");
        for (auto [x, v] : um)
        {
            if (!hm.find(x) || *hm.find(x) != v) fail("map lost");
        }
    }
    {
        HashSet hs(100000);
        set<ull> st;
        rep(i, 100000)
        {
            ull x = rng.next();
            if (hs.insert(x) != st.insert(x).second) fail("big insert");
        }
        for (ull x : st)
        {
            if (!hs.contains(x)) fail("big contains");
        }
        rep(i, 100000)
        {
            ull x = rng.next();
            if (hs.contains(x) != (st.count(x) > 0)) fail("big miss");
        }
        if ((ll)hs.a.size() < 200000) fail("table too small");
        hs.clear();
        if (hs.size() != 0) fail("clear size");
        for (ull x : st)
        {
            if (hs.contains(x)) fail("clear");
        }
    }
    cout << "ok" << endl;
}
