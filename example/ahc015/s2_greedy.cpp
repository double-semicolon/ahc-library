#include "base.h"

const int N = 10, M = N * N;

int pos(int d, int a, int i)
{
    if (d == 0)
        return i * N + a;
    if (d == 1)
        return (N - 1 - i) * N + a;
    if (d == 2)
        return a * N + i;
    return a * N + N - 1 - i;
}

struct St
{
    char g[M] = {};
    void put(int p, int c)
    {
        rep(i, M) if (!g[i] && --p == 0)
        {
            g[i] = c;
            return;
        }
    }
    void tilt(int d)
    {
        rep(a, N)
        {
            int k = 0;
            char b[N];
            rep(i, N)
            {
                int v = pos(d, a, i);
                if (g[v])
                    b[k++] = g[v], g[v] = 0;
            }
            rep(i, k) g[pos(d, a, i)] = b[i];
        }
    }
    int score() const
    {
        bool seen[M] = {};
        int st[M], res = 0;
        rep(s, M)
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

int pol(const St& s)
{
    int bd = 0;
    double bv = -1;
    rep(d, 4)
    {
        St x = s;
        x.tilt(d);
        double v = x.score() + rng.rnd01();
        if (v > bv)
            bv = v, bd = d;
    }
    return bd;
}

int main()
{
    int f[M];
    rep(i, M) cin >> f[i];
    St s;
    rep(t, M)
    {
        int p;
        cin >> p;
        s.put(p, f[t]);
        int d = pol(s);
        s.tilt(d);
        cout << "FBLR"[d] << endl;
    }
    cerr << "Score = " << s.score() << lf;
    return 0;
}
