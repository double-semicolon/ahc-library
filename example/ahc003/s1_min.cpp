#include "base.h"

const ll N = 30, Q = 1000;

struct Judge
{
    bool loc = false;
    ll k = 0;
    ll th[N][N], tv[N][N];
    vector<array<ll, 4>> qs;
    vll ta;
    vector<double> te;
    double sc = 0;
    void init()
    {
#ifdef LOCAL
        loc = true;
        rep(i, N) rep(j, N - 1) cin >> th[i][j];
        rep(i, N - 1) rep(j, N) cin >> tv[i][j];
        qs.resize(Q);
        ta.resize(Q);
        te.resize(Q);
        rep(q, Q)
        {
            rep(d, 4) cin >> qs[q][d];
            cin >> ta[q] >> te[q];
        }
#endif
    }
    array<ll, 4> next()
    {
        if (loc) return qs[k];
        array<ll, 4> r;
        rep(d, 4) cin >> r[d];
        return r;
    }
    ll ask(const string &p)
    {
        cout << p << endl;
        ll r;
        if (loc)
        {
            ll i = qs[k][0], j = qs[k][1], b = 0;
            for (char c : p)
            {
                if (c == 'U') b += tv[--i][j];
                if (c == 'D') b += tv[i++][j];
                if (c == 'L') b += th[i][--j];
                if (c == 'R') b += th[i][j++];
            }
            assert(i == qs[k][2] && j == qs[k][3]);
            r = llround(b * te[k]);
            sc += pow(0.998, Q - 1 - k) * ta[k] / b;
        }
        else
            cin >> r;
        k++;
        return r;
    }
    void fin()
    {
        if (!loc) return;
        cerr << "ms = " << timer.ms() << endl;
        cerr << "Score = " << llround(2312311 * sc) << endl;
    }
};

int main()
{
    Judge jd;
    jd.init();
    rep(q, Q)
    {
        auto [si, sj, ti, tj] = jd.next();
        string p;
        p += string(abs(ti - si), ti > si ? 'D' : 'U');
        p += string(abs(tj - sj), tj > sj ? 'R' : 'L');
        jd.ask(p);
    }
    jd.fin();
    return 0;
}
