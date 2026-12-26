#include "base.h"
#include "core/index_set.h"
#include "grid/conn_check.h"

struct Map
{
    int n, m, w2;
    int dd[4];
    vector<int> col;
    vector<char> in;
    vector<vector<int>> adj;
    vector<vector<char>> need;
    int zero = 0, bad = 0;
    IndexSet bd;
    Map(const vvll &c, int m_) : n(c.size()), m(m_), w2(n + 2)
    {
        dd[0] = -w2, dd[1] = w2, dd[2] = -1, dd[3] = 1;
        col.assign(w2 * w2, 0);
        adj.assign(m + 1, vector<int>(m + 1, 0));
        need.assign(m + 1, vector<char>(m + 1, 0));
        in.assign(w2 * w2, 0);
        rep(r, n) rep(q, n) col[(r + 1) * w2 + q + 1] = c[r][q], in[(r + 1) * w2 + q + 1] = 1;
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
        bd = IndexSet(w2 * w2);
        rep(p, w2 * w2) upd(p);
    }
    void upd(int p)
    {
        if (!in[p]) return;
        bool e = false;
        rep(d, 4) e |= col[p + dd[d]] != col[p];
        if (e) bd.add(p);
        else bd.del(p);
    }
    void ch(int x, int y, int v)
    {
        bad -= (adj[x][y] > 0) != need[x][y];
        adj[x][y] += v, adj[y][x] += v;
        bad += (adj[x][y] > 0) != need[x][y];
    }
    bool conn(int p) const { return conn_tab.ok4[nb8(col.data(), p, w2, col[p])]; }
    void apply(int p, int b)
    {
        int a = col[p];
        rep(d, 4)
        {
            int q = col[p + dd[d]];
            if (q != a) ch(a, q, -1);
            if (q != b) ch(b, q, 1);
        }
        zero += (b == 0) - (a == 0);
        col[p] = b;
        upd(p);
        rep(d, 4) upd(p + dd[d]);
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

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m;
    cin >> n >> m;
    vvll c(n, vll(n));
    vvin(c, n, n);
    Map s(c, m);
    const double TL = 1850;
    double T0 = argc > 1 ? atof(argv[1]) : 2, T1 = argc > 2 ? atof(argv[2]) : 0.4;
    int K = argc > 3 ? atoi(argv[3]) : 4;
    int ps[8], as[8];
    double T = T0;
    vector<int> bc = s.col;
    int best = s.zero;
    ll it = 0, acc = 0, acc2 = 0;
    while (true)
    {
        if ((it & 255) == 0)
        {
            double pr = timer.ms() / TL;
            if (pr >= 1) break;
            T = T0 * pow(T1 / T0, pr);
        }
        it++;
        int p = s.bd.pick();
        int a = s.col[p], b = s.col[p + s.dd[rng.rnd(4)]];
        if (a == b || !s.conn(p)) continue;
        s.apply(p, b);
        int d = (b == 0) - (a == 0), k = 1;
        ps[0] = p, as[0] = a;
        while (s.bad && k < K)
        {
            int p2 = ps[rng.rnd(k)] + s.dd[rng.rnd(4)];
            int a2 = s.col[p2];
            int b2 = s.in[p2] ? s.col[p2 + s.dd[rng.rnd(4)]] : a2;
            if (a2 == b2 || !s.conn(p2)) break;
            s.apply(p2, b2);
            d += (b2 == 0) - (a2 == 0);
            ps[k] = p2, as[k] = a2, k++;
        }
        if (s.bad || (d < 0 && rng.rnd01() >= exp(d / T)))
        {
            while (k--) s.apply(ps[k], as[k]);
            continue;
        }
        acc2 += k > 1;
        acc++;
        if (s.zero > best) best = s.zero, bc = s.col;
    }
    s.col = bc;
    s.print();
    cerr << "iter = " << it << " acc = " << acc << " acc2 = " << acc2 << " zero = " << best << lf;
    return 0;
}
