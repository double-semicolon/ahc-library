#include "base.h"
namespace a1
{
#define main m1
#include "../../example/ahc015/s1_min.cpp"
#undef main
}
namespace a2
{
#define main m2
#include "../../example/ahc015/s2_greedy.cpp"
#undef main
}
namespace a3
{
#define main m3
#include "../../example/ahc015/s3_playout.cpp"
#undef main
}
namespace a4
{
#define main m4
#include "../../example/ahc015/s4_fast.cpp"
#undef main
}
namespace a5
{
#define main m5
#include "../../example/ahc015/s5_rule.cpp"
#undef main
}

string run(function<int()> f, const string& in)
{
    istringstream is(in);
    ostringstream os, es;
    auto a = cin.rdbuf(is.rdbuf());
    auto b = cout.rdbuf(os.rdbuf());
    auto c = cerr.rdbuf(es.rdbuf());
    f();
    cin.rdbuf(a);
    cout.rdbuf(b);
    cerr.rdbuf(c);
    return os.str();
}

int sc(const string& in, const string& out)
{
    istringstream is(in), os(out);
    int f[100];
    rep(i, 100) is >> f[i];
    a2::St s;
    rep(t, 100)
    {
        int p;
        string d;
        is >> p;
        os >> d;
        assert(d.size() == 1 && string("FBLR").find(d) != string::npos);
        s.put(p, f[t]);
        s.tilt(string("FBLR").find(d));
    }
    string x;
    assert(!(os >> x));
    return s.score();
}

int main()
{
    ll tot[6] = {};
    rep(cs, 3)
    {
        string in;
        rep(i, 100) in += to_string(rng.rnd(3) + 1) + " ";
        in += "\n";
        rep(t, 100) in += to_string(rng.rnd(100 - t) + 1) + "\n";
        char a0[] = "a", d3[] = "3", d5[] = "5", tl[] = "30", on[] = "1", rr[] = "3", d0[] = "0", df[] = "100";
        char* v3[] = {a0, d3, tl};
        char* v4[] = {a0, d5, tl, on, rr};
        char* v5[] = {a0, d0};
        char* v6[] = {a0, df, tl, on, rr};
        tot[0] += sc(in, run([] { return a1::m1(); }, in));
        tot[1] += sc(in, run([] { return a2::m2(); }, in));
        tot[2] += sc(in, run([&] { return a3::m3(3, v3); }, in));
        tot[3] += sc(in, run([&] { return a4::m4(5, v4); }, in));
        tot[4] += sc(in, run([&] { return a5::m5(2, v5); }, in));
        tot[5] += sc(in, run([&] { return a5::m5(5, v6); }, in));
    }
    assert(tot[1] > tot[0]);
    assert(tot[3] > tot[0]);
    assert(tot[4] > 0 && tot[5] > tot[0]);
    cout << "ok" << endl;
    return 0;
}
