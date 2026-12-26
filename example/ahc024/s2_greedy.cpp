#include "base.h"
#include "grid/conn_check.h"

struct Map
{
    int n, m, w2;
    int dd[4];
    vector<int> col;
    vector<vector<int>> adj;
    vector<vector<char>> need;
    int zero = 0;
    Map(const vvll &c, int m_) : n(c.size()), m(m_), w2(n + 2)
    {
        dd[0] = -w2, dd[1] = w2, dd[2] = -1, dd[3] = 1;
        col.assign(w2 * w2, 0);
        adj.assign(m + 1, vector<int>(m + 1, 0));
        need.assign(m + 1, vector<char>(m + 1, 0));
        rep(r, n) rep(q, n) col[(r + 1) * w2 + q + 1] = c[r][q];
        rep(r, n + 1) rep(q, n + 1)
        {
            int p = r * w2 + q;
            for (int d : {1, 3})
            {
                int x = col[p], y = col[p + dd[d]];
                if (x != y) adj[x][y]++, adj[y][x]++;
            }
        }
        rep(x, m + 1) rep(y, m + 1) need[x][y] = adj[x][y] > 0;
    }
    void apply(int p, int b)
    {
        int a = col[p];
        rep(d, 4)
        {
            int q = col[p + dd[d]];
            if (q != a) adj[a][q]--, adj[q][a]--;
            if (q != b) adj[b][q]++, adj[q][b]++;
        }
        zero += (b == 0) - (a == 0);
        col[p] = b;
    }
    bool good(int a, int b, int p) const
    {
        if ((adj[a][b] > 0) != need[a][b]) return false;
        rep(d, 4)
        {
            int q = col[p + dd[d]];
            if (q != a && (adj[a][q] > 0) != need[a][q]) return false;
            if (q != b && (adj[b][q] > 0) != need[b][q]) return false;
        }
        return true;
    }
    bool try_move(int p, int b)
    {
        int a = col[p];
        if (a == b || !conn_tab.ok4[nb8(col.data(), p, w2, a)]) return false;
        apply(p, b);
        if (good(a, b, p)) return true;
        apply(p, a);
        return false;
    }
    void print() const
    {
        rep(r, n)
        {
            rep(q, n) cout << col[(r + 1) * w2 + q + 1] << (q + 1 < n ? " " : "");
            cout << lf;
        }
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m;
    cin >> n >> m;
    vvll c(n, vll(n));
    vvin(c, n, n);
    Map s(c, m);
    bool ch = true;
    ll sweep = 0;
    while (ch)
    {
        ch = false;
        sweep++;
        rep(r, n) rep(q, n)
        {
            int p = (r + 1) * s.w2 + q + 1;
            if (s.col[p] == 0) continue;
            bool z = false;
            rep(d, 4) z |= s.col[p + s.dd[d]] == 0;
            if (z && s.try_move(p, 0)) ch = true;
        }
    }
    s.print();
    cerr << "sweep = " << sweep << " zero = " << s.zero << lf;
    return 0;
}
