// ビームサーチ（差分更新型）：1つの状態を apply と undo で動かして使い回す
#pragma once
#include "../base.h"

template <class S, class A>
struct BeamDiff {
    struct Cand {
        double ev;
        ull h;
        int par;
        A a;
    };
    struct E {
        int k;
        A a;
    };
    S* st = nullptr;
    vector<E> tr, nt;
    vector<A> fix, stk;
    vector<double> ev;
    vector<Cand> cd;
    vector<int> tb;
    bool dedup = true;

    void init(S& s0) {
        st = &s0;
        tr.assign(1, E{2, A()});
        fix.clear();
        ev.assign(1, 0);
    }

    ll size() const { return ev.size(); }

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
        stk.clear();
        int li = 0;
        for (auto& e : tr) {
            if (e.k == 0) {
                st->apply(e.a);
                stk.push_back(e.a);
            } else if (e.k == 1) {
                st->undo(stk.back());
                stk.pop_back();
            } else {
                st->cands([&](const A& a, double v, ull h) { cd.push_back({v, h, li, a}); });
                li++;
            }
        }
        if (cd.empty()) return false;
        pick(w);
        sort(cd.begin(), cd.end(), [](const Cand& x, const Cand& y) { return x.par < y.par; });
        nt.clear();
        ev.clear();
        stk.clear();
        size_t pend = 0, ci = 0;
        li = 0;
        for (auto& e : tr) {
            if (e.k == 0) {
                stk.push_back(e.a);
                pend++;
            } else if (e.k == 1) {
                if (pend) pend--;
                else nt.push_back({1, A()});
                stk.pop_back();
            } else {
                if (ci < cd.size() && cd[ci].par == li) {
                    for (size_t j = stk.size() - pend; j < stk.size(); j++) nt.push_back({0, stk[j]});
                    pend = 0;
                    while (ci < cd.size() && cd[ci].par == li) {
                        nt.push_back({0, cd[ci].a});
                        nt.push_back({2, A()});
                        nt.push_back({1, A()});
                        ev.push_back(cd[ci].ev);
                        ci++;
                    }
                }
                li++;
            }
        }
        ll d = 0, mn = INF, hd = 0;
        bool up = false;
        for (auto& e : nt) {
            if (e.k == 0) {
                if (up) mn = min(mn, d);
                d++;
            } else if (e.k == 1) {
                d--;
                up = true;
            }
        }
        while (nt[hd].k == 0) hd++;
        ll cut = min(mn, hd);
        for (ll j = 0; j < cut; j++) {
            st->apply(nt[j].a);
            fix.push_back(nt[j].a);
        }
        tr.assign(nt.begin() + cut, nt.end() - cut);
        return true;
    }

    ll best() const { return max_element(ev.begin(), ev.end()) - ev.begin(); }

    vector<A> path(ll i) const {
        vector<A> res = fix;
        ll li = 0;
        for (auto& e : tr) {
            if (e.k == 0) res.push_back(e.a);
            else if (e.k == 1) res.pop_back();
            else if (li++ == i) break;
        }
        return res;
    }

    vector<A> run(S& s0, ll turns, ll w) {
        init(s0);
        for (ll t = 0; t < turns; t++) {
            if (!step(w)) break;
        }
        return path(best());
    }

    vector<A> run_tl(S& s0, ll turns, double end_ms, ll w0, ll wmax) {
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
