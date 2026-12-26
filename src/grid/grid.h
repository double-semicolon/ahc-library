// マス目：マスの番号化、4方向・8方向、UDLR、壁つきの隣接、BFS と経路の復元
#pragma once
#include "../base.h"

const int DR[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
const int DC[8] = {0, 0, -1, 1, -1, 1, -1, 1};
const char DCH[] = "UDLR";

inline int dir_of(char ch) { return ch == 'U' ? 0 : ch == 'D' ? 1 : ch == 'L' ? 2 : ch == 'R' ? 3 : -1; }

struct Grid
{
    int h, w, n;
    vector<array<int, 4>> to;
    Grid(int h_, int w_) : h(h_), w(w_), n(h_ * w_), to(h_ * w_)
    {
        rep(r, h) rep(c, w) rep(d, 4)
        {
            int nr = r + DR[d], nc = c + DC[d];
            to[r * w + c][d] = in(nr, nc) ? nr * w + nc : -1;
        }
    }
    int id(int r, int c) const { return r * w + c; }
    int row(int v) const { return v / w; }
    int col(int v) const { return v % w; }
    bool in(int r, int c) const { return 0 <= r && r < h && 0 <= c && c < w; }
    int manh(int a, int b) const { return abs(row(a) - row(b)) + abs(col(a) - col(b)); }
    void cut(int v, int d)
    {
        int u = to[v][d];
        if (u < 0) return;
        to[v][d] = -1;
        to[u][d ^ 1] = -1;
    }
    void block(int v) { rep(d, 4) cut(v, d); }
    void walls(const vs &hw, const vs &vw)
    {
        rep(r, h - 1) rep(c, w) if (hw[r][c] == '1') cut(id(r, c), 1);
        rep(r, h) rep(c, w - 1) if (vw[r][c] == '1') cut(id(r, c), 3);
    }
    void cells(const vs &g, char ng = '#')
    {
        rep(r, h) rep(c, w) if (g[r][c] == ng) block(id(r, c));
    }
    vector<int> bfs(int s) const
    {
        vector<int> dist(n, -1), que(n);
        int qh = 0, qt = 0;
        dist[s] = 0;
        que[qt++] = s;
        while (qh < qt)
        {
            int v = que[qh++];
            for (int u : to[v])
                if (u >= 0 && dist[u] < 0)
                {
                    dist[u] = dist[v] + 1;
                    que[qt++] = u;
                }
        }
        return dist;
    }
    vector<vector<int>> all_dist() const
    {
        vector<vector<int>> res(n);
        rep(s, n) res[s] = bfs(s);
        return res;
    }
    int step(int v, const vector<int> &dt) const
    {
        rep(d, 4) if (to[v][d] >= 0 && dt[to[v][d]] == dt[v] - 1) return d;
        return -1;
    }
    string path(int s, const vector<int> &dt) const
    {
        string res;
        if (dt[s] < 0) return res;
        int v = s;
        while (dt[v] > 0)
        {
            int d = step(v, dt);
            res += DCH[d];
            v = to[v][d];
        }
        return res;
    }
    int walk(int v, const string &s) const
    {
        for (char ch : s)
        {
            int d = dir_of(ch);
            if (d < 0 || to[v][d] < 0) return -1;
            v = to[v][d];
        }
        return v;
    }
};
