#include "base.h"
namespace a1
{
#define main(...) z1 = 0; void m1(__VA_ARGS__)
#include "../../example/ahc001/s1_min.cpp"
#undef main
}
namespace a2
{
#define main(...) z2 = 0; void m2(__VA_ARGS__)
#include "../../example/ahc001/s2_greedy.cpp"
#undef main
}
namespace a3
{
#define main(...) z3 = 0; void m3(__VA_ARGS__)
#include "../../example/ahc001/s3_sa.cpp"
#undef main
}
namespace a4
{
#define main(...) z4 = 0; void m4(__VA_ARGS__)
#include "../../example/ahc001/s4_push.cpp"
#undef main
}
namespace a5
{
#define main(...) z5 = 0; void m5(__VA_ARGS__)
#include "../../example/ahc001/s5_reshape.cpp"
#undef main
}

string run(function<void()> f, const string& in)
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

double check(ll n, const vll& x, const vll& y, const vll& r, const string& out)
{
    istringstream is(out);
    vector<array<ll, 4>> b(n);
    rep(i, n) rep(k, 4) assert(is >> b[i][k]);
    double p = 0;
    rep(i, n)
    {
        assert(0 <= b[i][0] && b[i][0] < b[i][2] && b[i][2] <= 10000);
        assert(0 <= b[i][1] && b[i][1] < b[i][3] && b[i][3] <= 10000);
        assert(b[i][0] <= x[i] && x[i] < b[i][2] && b[i][1] <= y[i] && y[i] < b[i][3]);
        rep(j, i) assert(!(b[i][0] < b[j][2] && b[j][0] < b[i][2] && b[i][1] < b[j][3] && b[j][1] < b[i][3]));
        double s = (double)(b[i][2] - b[i][0]) * (b[i][3] - b[i][1]);
        double q = 1 - min(s, (double)r[i]) / max(s, (double)r[i]);
        p += 1 - q * q;
    }
    return p / n;
}

int main()
{
    static char e1[] = "MI=200000";
    putenv(e1);
    rep(tc, 3)
    {
        ll n = 50 + tc * 40;
        set<pll> st;
        while ((ll)st.size() < n) st.insert({rng.rnd(10000), rng.rnd(10000)});
        set<ll> cut;
        while ((ll)cut.size() < n - 1) cut.insert(rng.rnd(1, 100000000));
        vll q(all(cut));
        q.insert(q.begin(), 0);
        q.pub(100000000);
        vll x, y, r(n);
        for (auto [a, b] : st) x.pub(a), y.pub(b);
        rep(i, n) r[i] = q[i + 1] - q[i];
        string in = to_string(n) + "\n";
        rep(i, n) in += to_string(x[i]) + " " + to_string(y[i]) + " " + to_string(r[i]) + "\n";
        double p1 = check(n, x, y, r, run([] { a1::m1(); }, in));
        double p2 = check(n, x, y, r, run([] { a2::m2(); }, in));
        static char t0[] = "a", t1[] = "150";
        static char* av[] = {t0, t1, nullptr};
        timer.reset();
        double p3 = check(n, x, y, r, run([] { a3::m3(2, av); }, in));
        double p4 = check(n, x, y, r, run([] { a4::m4(); }, in));
        double p5 = check(n, x, y, r, run([] { a5::m5(); }, in));
        assert(p1 < 0.01);
        assert(p2 > 0.6);
        assert(p3 > p2);
        assert(p4 > p2);
        assert(p5 > p2);
    }
    cout << "ok" << lf;
}
