#include "core/hash_set.h"

void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}

struct Cand
{
    ll score;
    ull h;
    ll id;
};

void t0(ll cap, ull h)
{
#include "src/core/hash_set_0.inc"
    if (!fresh || !has || c != 1 || !gone) fail("0");
    if (seen.size() != 0 || seen.contains(h)) fail("0 clear");
    if (!seen.insert(h) || seen.insert(h)) fail("0 again");
}

vector<Cand> pick(vector<Cand> cand, HashSet &seen, ll w)
{
    vector<Cand> nxt = {Cand{0, 0, -1}};
#include "src/core/hash_set_1.inc"
    return nxt;
}

void t2(ll cap, const vector<pair<ull, ll>> &qs)
{
    map<ull, ll> want;
    HashMap<ll> keep(cap);
    for (auto [h, d] : qs)
    {
        if (!want.count(h) || d < want[h]) want[h] = d;
        {
#include "src/core/hash_set_2.inc"
            if (best.size() != 1 || *best.find(h) != d) fail("2 single");
        }
        HashMap<ll> &best = keep;
        ll *q = best.find(h);
        if (q == nullptr)
            best[h] = d;
        else if (d < *q)
            *q = d;
    }
    if (keep.size() != (ll)want.size()) fail("2 size");
    for (auto [h, d] : want)
    {
        if (*keep.find(h) != d) fail("2 value");
    }
}

int main()
{
    rep(it, 300)
    {
        t0(rng.rnd(1, 50), rng.next());
        ll w = rng.rnd(1, 30), m = rng.rnd(0, 200), kinds = rng.rnd(1, 80);
        vector<Cand> cand(m);
        rep(i, m) cand[i] = Cand{rng.rnd(-50, 50), (ull)rng.rnd(kinds) * 0x9e3779b97f4a7c15ULL, i};
        HashSet seen(w);
        rep(round, 3)
        {
            vector<Cand> got = pick(cand, seen, w);
            map<ull, ll> top;
            for (const Cand &c : cand)
            {
                if (!top.count(c.h) || top[c.h] < c.score) top[c.h] = c.score;
            }
            vll sc;
            for (auto [h, s] : top) sc.push_back(s);
            sort(sc.rbegin(), sc.rend());
            if ((ll)sc.size() > w) sc.resize(w);
            if (got.size() != sc.size()) fail("1 size");
            set<ull> hs;
            rep(i, got.size())
            {
                if (got[i].score != sc[i]) fail("1 score");
                if (!hs.insert(got[i].h).second) fail("1 dup");
            }
        }
        vector<pair<ull, ll>> qs(rng.rnd(1, 60));
        for (auto &[h, d] : qs) h = rng.rnd(20) << 50, d = rng.rnd(100);
        t2(20, qs);
    }
    cout << "ok" << endl;
}
