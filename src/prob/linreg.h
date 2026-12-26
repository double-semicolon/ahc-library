// 最小二乗法（リッジ）：観測 y ≒ Σ x[i] * w[i] から重み w を求める
#pragma once
#include "../base.h"

struct LinReg
{
    ll n;
    vector<vector<double>> a;
    vector<double> b;
    LinReg(ll n_) : n(n_), a(n_, vector<double>(n_, 0.0)), b(n_, 0.0) {}
    void add(const vector<double> &x, double y, double wt = 1.0)
    {
        rep(i, n) if (x[i] != 0)
        {
            double t = wt * x[i];
            rep(j, n) a[i][j] += t * x[j];
            b[i] += t * y;
        }
    }
    void add_sp(const vector<pair<ll, double>> &x, double y, double wt = 1.0)
    {
        for (auto &[i, xi] : x)
        {
            for (auto &[j, xj] : x) a[i][j] += wt * xi * xj;
            b[i] += wt * xi * y;
        }
    }
    void add_ids(const vll &ids, double y, double wt = 1.0)
    {
        for (ll i : ids)
        {
            for (ll j : ids) a[i][j] += wt;
            b[i] += wt * y;
        }
    }
    vector<vector<double>> chol(double lam) const
    {
        vector<vector<double>> l = a;
        rep(i, n) l[i][i] += lam;
        rep(i, n) rep(j, i + 1)
        {
            double s = l[i][j];
            rep(k, j) s -= l[i][k] * l[j][k];
            if (i == j)
                l[i][i] = sqrt(max(s, 1e-12));
            else
                l[i][j] = s / l[j][j];
        }
        return l;
    }
    void subst(const vector<vector<double>> &l, vector<double> &v) const
    {
        rep(i, n)
        {
            rep(k, i) v[i] -= l[i][k] * v[k];
            v[i] /= l[i][i];
        }
        for (ll i = n - 1; i >= 0; i--)
        {
            rep(k, i + 1, n) v[i] -= l[k][i] * v[k];
            v[i] /= l[i][i];
        }
    }
    vector<double> solve(double lam, const vector<double> &prior = {}) const
    {
        vector<double> v = b;
        if (!prior.empty()) rep(i, n) v[i] += lam * prior[i];
        subst(chol(lam), v);
        return v;
    }
    vector<vector<double>> inv(double lam) const
    {
        vector<vector<double>> l = chol(lam), r(n, vector<double>(n, 0.0));
        rep(i, n)
        {
            r[i][i] = 1;
            subst(l, r[i]);
        }
        return r;
    }
    vector<double> var(double lam) const
    {
        vector<vector<double>> r = inv(lam);
        vector<double> d(n);
        rep(i, n) d[i] = r[i][i];
        return d;
    }
};
