#include "base.h"
#include "pattern/cand_prune_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 2000)
    {
        ll n = rng.rnd(0, 40), C = rng.rnd(0, 50), R = it % 2 ? 5 : 1000;
        vll key(n);
        rep(i, n) key[i] = rng.rnd(R) - R / 2;
        vll id = cand_top(key, C);
        vector<pll> v;
        rep(i, n) v.push_back({key[i], i});
        sort(v.begin(), v.end());
        ll k = min(C, n);
        if ((ll)id.size() != k)
            fail("size");
        rep(o, k) if (id[o] != v[o].second) fail("order");
    }
    cout << "ok" << endl;
}
