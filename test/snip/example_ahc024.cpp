#include "base.h"
#include "core/index_set.h"
#include "grid/conn_check.h"
namespace a1
{
#define main m1
#include "../../example/ahc024/s1_min.cpp"
#undef main
}
namespace a2
{
#define main m2
#include "../../example/ahc024/s2_greedy.cpp"
#undef main
}
namespace a3
{
#define main m3
#include "../../example/ahc024/s3_sa.cpp"
#undef main
}
namespace a4
{
#define main m4
#include "../../example/ahc024/s4_fast.cpp"
#undef main
}
namespace a5
{
#define main m5
#include "../../example/ahc024/s5_pair.cpp"
#undef main
}
namespace a6
{
#define main m6
#include "../../example/ahc024/s6_chain.cpp"
#undef main
}
namespace a7
{
#define main m7
#include "../../example/ahc024/t_depth.cpp"
#undef main
}

string run(function<void()> f, const string &in)
{
    istringstream is(in);
    ostringstream os;
    auto a = cin.rdbuf(is.rdbuf());
    auto b = cout.rdbuf(os.rdbuf());
    timer.st = chrono::steady_clock::now() - chrono::milliseconds(1700);
    f();
    cin.rdbuf(a);
    cout.rdbuf(b);
    cin.clear();
    return os.str();
}

set<pll> info(ll n, ll m, const vvll &c)
{
    vvll g(n + 2, vll(n + 2, 0));
    rep(i, n) rep(j, n) g[i + 1][j + 1] = c[i][j];
    set<pll> ad;
    vvll seen(n + 2, vll(n + 2, 0));
    vll cnt(m + 1, 0);
    const ll dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    rep(i, n + 2) rep(j, n + 2)
    {
        rep(d, 4)
        {
            ll y = i + dr[d], x = j + dc[d];
            if (y < 0 || y > n + 1 || x < 0 || x > n + 1) continue;
            if (g[i][j] < g[y][x]) ad.insert({g[i][j], g[y][x]});
        }
        if (seen[i][j]) continue;
        cnt[g[i][j]]++;
        vector<pll> st = {{i, j}};
        seen[i][j] = 1;
        while (!st.empty())
        {
            auto [r, q] = st.back();
            st.pob();
            rep(d, 4)
            {
                ll y = r + dr[d], x = q + dc[d];
                if (y < 0 || y > n + 1 || x < 0 || x > n + 1) continue;
                if (seen[y][x] || g[y][x] != g[r][q]) continue;
                seen[y][x] = 1;
                st.pub({y, x});
            }
        }
    }
    rep(k, m + 1) assert(cnt[k] == 1);
    return ad;
}

int main()
{
    ios::sync_with_stdio(false);
    rep(tc, 2)
    {
        ll n = 50, m = 100;
        vvll c(n, vll(n, 0));
        ll left = n * n;
        rep(k, m)
        {
            while (true)
            {
                ll i = rng.rnd(n), j = rng.rnd(n);
                if (c[i][j]) continue;
                c[i][j] = k + 1, left--;
                break;
            }
        }
        const ll dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        while (left)
        {
            ll i = rng.rnd(n), j = rng.rnd(n), d = rng.rnd(4);
            ll y = i + dr[d], x = j + dc[d];
            if (c[i][j] || y < 0 || y >= n || x < 0 || x >= n || !c[y][x]) continue;
            c[i][j] = c[y][x], left--;
        }
        ostringstream os;
        os << n << " " << m << lf;
        rep(i, n) rep(j, n) os << c[i][j] << (j + 1 < n ? " " : "\n");
        string in = os.str();
        set<pll> ad = info(n, m, c);
        char *av[1] = {nullptr};
        vector<function<void()>> fs = {[&] { a1::m1(); }, [&] { a2::m2(); }, [&] { a3::m3(1, av); }, [&] { a4::m4(1, av); }, [&] { a5::m5(1, av); }, [&] { a6::m6(1, av); }, [&] { a7::m7(1, av); }};
        vll zs;
        for (auto &f : fs)
        {
            istringstream is(run(f, in));
            vvll o(n, vll(n));
            ll z = 0;
            rep(i, n) rep(j, n)
            {
                assert(is >> o[i][j]);
                assert(0 <= o[i][j] && o[i][j] <= m);
                z += o[i][j] == 0;
            }
            assert(info(n, m, o) == ad);
            zs.pub(z);
        }
        assert(zs[0] == 0 && zs[1] > 0);
        rep(k, 2, 7) assert(zs[k] > zs[1]);
    }
    cout << "ok" << lf;
    return 0;
}
