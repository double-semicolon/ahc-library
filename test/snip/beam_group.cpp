#include "base.h"
#include "pattern/beam_group_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    rep(it, 5000)
    {
        ll n = rng.rnd(0, 30), m = rng.rnd(0, 4), w = rng.rnd(0, 12), kn = rng.rnd(1, 6), sn = rng.rnd(1, 10);
        vector<pair<double, ll>> c(n);
        rep(i, n) c[i] = {(double)rng.rnd(sn), rng.rnd(kn) * 1000003 - 7};
        vll ok;
        rep(i, n)
        {
            ll b = 0;
            rep(j, n) if (c[j].second == c[i].second && (c[j].first > c[i].first || (c[j].first == c[i].first && j < i))) b++;
            if (b < m)
                ok.push_back(i);
        }
        vll ex;
        while ((ll)ex.size() < w && !ok.empty())
        {
            ll p = 0;
            rep(q, ok.size()) if (c[ok[q]].first > c[ok[p]].first || (c[ok[q]].first == c[ok[p]].first && ok[q] < ok[p])) p = q;
            ex.push_back(ok[p]);
            ok.erase(ok.begin() + p);
        }
        if (pick(c, m, w) != ex)
            fail("diff");
    }
    cout << "ok" << endl;
}
