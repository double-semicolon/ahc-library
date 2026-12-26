#include "base.h"
#include "prob/linreg.h"
#define LOCAL
namespace a1
{
#define main m1
#include "../../example/ahc003/s1_min.cpp"
#undef main
}
namespace a2
{
#define main m2
#include "../../example/ahc003/s2_each.cpp"
#undef main
}
namespace a3
{
#define main m3
#include "../../example/ahc003/s3_linreg.cpp"
#undef main
}
namespace a4
{
#define main m4
#include "../../example/ahc003/s4_split.cpp"
#undef main
}

double run(function<int()> f, const string &in)
{
    istringstream is(in);
    ostringstream os, es;
    auto a = cin.rdbuf(is.rdbuf());
    auto b = cout.rdbuf(os.rdbuf());
    auto c = cerr.rdbuf(es.rdbuf());
    timer.reset();
    f();
    cin.rdbuf(a);
    cout.rdbuf(b);
    cerr.rdbuf(c);
    cin.clear();
    string o = os.str(), e = es.str();
    assert(count(all(o), '\n') == 1000);
    size_t p = e.rfind("Score = ");
    assert(p != string::npos);
    return atof(e.c_str() + p + 8);
}

int main()
{
    const ll n = 30;
    ostringstream in;
    vll hr(n), vc(n);
    rep(i, n) hr[i] = rng.rnd(2000, 8000), vc[i] = rng.rnd(2000, 8000);
    rep(i, n)
    {
        rep(j, n - 1) in << hr[i] + rng.rnd(-500, 501) << " ";
        in << "\n";
    }
    rep(i, n - 1)
    {
        rep(j, n) in << vc[j] + rng.rnd(-500, 501) << " ";
        in << "\n";
    }
    rep(q, 1000)
    {
        ll si, sj, ti, tj;
        do
        {
            si = rng.rnd(n), sj = rng.rnd(n), ti = rng.rnd(n), tj = rng.rnd(n);
        } while (abs(si - ti) + abs(sj - tj) < 10);
        in << si << " " << sj << " " << ti << " " << tj << " " << (abs(si - ti) + abs(sj - tj)) * 1500 << " " << 0.9 + 0.2 * rng.rnd01() << "\n";
    }
    string s = in.str();
    double r1 = run(a1::m1, s), r2 = run(a2::m2, s), r3 = run(a3::m3, s), r4 = run(a4::m4, s);
    assert(r1 > 0 && r2 > r1 && r3 > r2 && r4 > r1);
    cout << "ok" << endl;
}
