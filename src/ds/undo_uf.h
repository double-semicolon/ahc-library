// 元に戻せる Union-Find：併合を新しい順に取り消せる
#pragma once
#include "../base.h"

struct UndoUF
{
    ll n = 0, comp = 0;
    vector<int> p;
    vector<pair<int, int>> hist;
    UndoUF() {}
    UndoUF(ll n_) { init(n_); }
    void init(ll n_)
    {
        n = n_;
        comp = n;
        p.assign(n, -1);
        hist.clear();
    }
    ll leader(ll a) const
    {
        while (p[a] >= 0) a = p[a];
        return a;
    }
    bool same(ll a, ll b) const { return leader(a) == leader(b); }
    ll size(ll a) const { return -p[leader(a)]; }
    ll count() const { return comp; }
    bool merge(ll a, ll b)
    {
        a = leader(a);
        b = leader(b);
        if (a == b)
        {
            hist.emplace_back(-1, 0);
            return false;
        }
        if (p[a] > p[b]) swap(a, b);
        hist.emplace_back((int)b, p[b]);
        p[a] += p[b];
        p[b] = (int)a;
        comp--;
        return true;
    }
    void undo()
    {
        assert(!hist.empty());
        auto [b, pb] = hist.back();
        hist.pop_back();
        if (b < 0) return;
        int a = p[b];
        p[b] = pb;
        p[a] -= pb;
        comp++;
    }
    ll snapshot() const { return hist.size(); }
    void rollback(ll t)
    {
        while ((ll)hist.size() > t) undo();
    }
};
