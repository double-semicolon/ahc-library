// ビームサーチ（状態をコピーする型）：状態に apply と cands を書けば動く
#pragma once
#include "../base.h"

template <class S, class A>
struct Beam {
    struct Cand {
        double ev;
        ull h;
        int par;
        A a;
    };
    struct Node {
        int par;
        A a;
    };
    vector<S> cur, nx;
    vector<int> id, nid;
    vector<double> ev, nev;
    vector<Node> hist;
    vector<Cand> cd;
    vector<int> tb;
    bool dedup = true;

    void init(const S& s0) {
        cur.assign(1, s0);
        id.assign(1, -1);
        ev.assign(1, 0);
        hist.clear();
    }

    ll size() const { return cur.size(); }

    void pick(ll w) {
        if (dedup) {
            int lg = 1;
            while ((1ULL << lg) < cd.size() * 2) lg++;
            tb.assign(1ULL << lg, -1);
            size_t k = 0, m = (1ULL << lg) - 1;
            for (size_t i = 0; i < cd.size(); i++) {
                size_t p = (cd[i].h * 0x9E3779B97F4A7C15ULL) >> (64 - lg);
                while (tb[p] >= 0 && cd[tb[p]].h != cd[i].h) p = (p + 1) & m;
                if (tb[p] < 0) {
                    tb[p] = k;
                    if (k != i) cd[k] = cd[i];
                    k++;
                } else if (cd[tb[p]].ev < cd[i].ev) {
                    cd[tb[p]] = cd[i];
                }
            }
            cd.erase(cd.begin() + k, cd.end());
        }
        if ((ll)cd.size() > w) {
            nth_element(cd.begin(), cd.begin() + w, cd.end(), [](const Cand& x, const Cand& y) { return x.ev != y.ev ? x.ev > y.ev : x.h > y.h; });
            cd.erase(cd.begin() + w, cd.end());
        }
    }

    bool step(ll w) {
        cd.clear();
        for (size_t i = 0; i < cur.size(); i++) {
            cur[i].cands([&](const A& a, double e, ull h) { cd.push_back({e, h, (int)i, a}); });
        }
        if (cd.empty()) return false;
        pick(w);
        size_t k = cd.size();
        nx.resize(k);
        nid.resize(k);
        nev.resize(k);
        for (size_t j = 0; j < k; j++) {
            nx[j] = cur[cd[j].par];
            nx[j].apply(cd[j].a);
            hist.push_back({id[cd[j].par], cd[j].a});
            nid[j] = (int)hist.size() - 1;
            nev[j] = cd[j].ev;
        }
        swap(cur, nx);
        swap(id, nid);
        swap(ev, nev);
        return true;
    }

    ll best() const { return max_element(ev.begin(), ev.end()) - ev.begin(); }

    vector<A> path(ll i) const {
        vector<A> res;
        for (int v = id[i]; v >= 0; v = hist[v].par) res.push_back(hist[v].a);
        reverse(res.begin(), res.end());
        return res;
    }

    vector<A> run(const S& s0, ll turns, ll w) {
        init(s0);
        for (ll t = 0; t < turns; t++) {
            if (!step(w)) break;
        }
        return path(best());
    }

    vector<A> run_tl(const S& s0, ll turns, double end_ms, ll w0, ll wmax) {
        init(s0);
        ll w = w0;
        double k = 0;
        for (ll t = 0; t < turns; t++) {
            double t0 = timer.ms();
            ll n = size();
            if (!step(w)) break;
            double t1 = timer.ms();
            double c = (t1 - t0) / n;
            k = (t == 0 ? c : k * 0.7 + c * 0.3);
            double per = (end_ms - t1) / max(1LL, turns - t - 1);
            ll nw = (k > 0 ? (ll)(per / k) : w * 2);
            w = max(1LL, min({nw, w * 2, wmax}));
        }
        return path(best());
    }
};
