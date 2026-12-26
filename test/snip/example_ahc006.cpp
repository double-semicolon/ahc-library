#include "base.h"
namespace a1
{
#define main m1
#include "../../example/ahc006/s1_min.cpp"
#undef main
}
namespace a2
{
#define main m2
#include "../../example/ahc006/s2_greedy.cpp"
#undef main
}
namespace a3
{
#define main m3
#include "../../example/ahc006/s3_sa.cpp"
#undef main
}
namespace a4
{
#define main m4
#include "../../example/ahc006/s4_near.cpp"
#undef main
}
namespace a5
{
#define main m5
#include "../../example/ahc006/s5_tune.cpp"
#undef main
}

string run(function<int()> f, const string& in)
{
    istringstream is(in);
    ostringstream os;
    auto a = cin.rdbuf(is.rdbuf());
    auto b = cout.rdbuf(os.rdbuf());
    f();
    cin.rdbuf(a);
    cout.rdbuf(b);
    cin.clear();
    return os.str();
}

ll check(const vector<array<ll, 4>>& od, const string& out)
{
    istringstream is(out);
    ll m, n;
    assert(is >> m);
    assert(m == 50);
    vll r(m);
    rep(i, m) assert(is >> r[i]);
    set<ll> st(all(r));
    assert((ll)st.size() == m);
    assert(is >> n);
    vll x(n), y(n);
    rep(i, n) assert(is >> x[i] >> y[i]);
    assert(x[0] == 400 && y[0] == 400 && x[n - 1] == 400 && y[n - 1] == 400);
    for (ll o : r)
    {
        assert(1 <= o && o <= 1000);
        auto& q = od[o - 1];
        ll p = -1;
        rep(i, n) if (p < 0 && x[i] == q[0] && y[i] == q[1]) p = i;
        assert(p >= 0);
        bool ok = false;
        rep(i, p + 1, n) if (x[i] == q[2] && y[i] == q[3]) ok = true;
        assert(ok);
    }
    ll t = 0;
    rep(i, n - 1) t += abs(x[i] - x[i + 1]) + abs(y[i] - y[i + 1]);
    return t;
}

int main()
{
    vector<array<ll, 4>> od(1000);
    string in;
    rep(i, 1000)
    {
        rep(k, 4) od[i][k] = rng.rnd(801);
        rep(k, 4) in += to_string(od[i][k]) + (k == 3 ? "\n" : " ");
    }
    ll t1 = check(od, run(a1::m1, in));
    ll t2 = check(od, run(a2::m2, in));
    ll t3 = check(od, run(a3::m3, in));
    ll t4 = check(od, run(a4::m4, in));
    ll t5 = check(od, run(a5::m5, in));
    assert(t2 < t1 && t3 <= t2);
    assert(t4 < t1 && t5 < t1);
    cout << "ok" << lf;
    return 0;
}
