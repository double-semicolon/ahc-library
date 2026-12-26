#include "base.h"

const int N = 10, M = N * N;
int P[4][N][N];

void init()
{
    rep(a, N) rep(i, N)
    {
        P[0][a][i] = i * N + a;
        P[1][a][i] = (N - 1 - i) * N + a;
        P[2][a][i] = a * N + i;
        P[3][a][i] = a * N + N - 1 - i;
    }
}

struct St
{
    char g[M] = {};
    void put(int p, int c)
    {
        for (int i = 0; i < M; i++)
            if (!g[i] && --p == 0)
            {
                g[i] = c;
                return;
            }
    }
    void tilt(int d)
    {
        for (int a = 0; a < N; a++)
        {
            const int* q = P[d][a];
            int k = 0;
            for (int i = 0; i < N; i++)
            {
                char c = g[q[i]];
                if (c)
                    g[q[i]] = 0, g[q[k++]] = c;
            }
        }
    }
    int score() const
    {
        bool seen[M] = {};
        int st[M], res = 0;
        for (int s = 0; s < M; s++)
        {
            if (!g[s] || seen[s])
                continue;
            int top = 0, cnt = 0;
            st[top++] = s, seen[s] = true;
            while (top)
            {
                int v = st[--top], r = v / N, c = v % N;
                cnt++;
                auto go = [&](int w) {
                    if (g[w] == g[v] && !seen[w])
                        seen[w] = true, st[top++] = w;
                };
                if (r > 0)
                    go(v - N);
                if (r + 1 < N)
                    go(v + N);
                if (c > 0)
                    go(v - 1);
                if (c + 1 < N)
                    go(v + 1);
            }
            res += cnt * cnt;
        }
        return res;
    }
};

void step(St& s)
{
    St b;
    double bv = -1;
    rep(d, 4)
    {
        St x = s;
        x.tilt(d);
        double v = x.score() + rng.rnd01();
        if (v > bv)
            bv = v, b = x;
    }
    s = b;
}

int think(const St& s, int t, const int* f, int D, double until, bool strat, int R, ll& it)
{
    double tot[4] = {};
    int seq[M], e = min(M, t + 1 + D), off = rng.rnd(M);
    ll r = 0;
    do
    {
        rep(u, t + 1, e) seq[u] = rng.rnd(M - u) + 1;
        if (strat)
            seq[t + 1] = (r + off) % (M - t - 1) + 1;
        rep(d, 4)
        {
            St x = s;
            x.tilt(d);
            rep(u, t + 1, e)
            {
                x.put(seq[u], f[u]);
                if (u + 1 < M)
                    step(x);
            }
            tot[d] += x.score();
        }
        r++;
    } while (R ? r < R : timer.ms() < until);
    it += r;
    int bd = 0;
    rep(d, 4) if (tot[d] > tot[bd]) bd = d;
    return bd;
}

int main(int argc, char** argv)
{
    int D = argc > 1 ? atoi(argv[1]) : 5;
    double tl = argc > 2 ? atof(argv[2]) : 1800;
    bool strat = argc > 3 ? atoi(argv[3]) : 1;
    int R = argc > 4 ? atoi(argv[4]) : 0;
    init();
    int f[M];
    rep(i, M) cin >> f[i];
    St s;
    ll it = 0;
    rep(t, M)
    {
        int p;
        cin >> p;
        s.put(p, f[t]);
        int d = 0;
        if (t + 1 < M)
        {
            double now = timer.ms();
            d = think(s, t, f, D, now + (tl - now) / (M - 1 - t), strat, R, it);
        }
        s.tilt(d);
        cout << "FBLR"[d] << endl;
    }
    cerr << "iter = " << it << lf;
    return 0;
}
