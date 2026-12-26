#include "base.h"
#include "pattern/grid_tilt_0.inc"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    const int R4[4] = {-1, 1, 0, 0}, C4[4] = {0, 0, -1, 1};
    rep(it, 3000)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8), d = rng.rnd(4);
        Tilt g(h, w);
        rep(p, h * w) if (rng.rnd(3) == 0) g.a[p] = rng.rnd(1, 4);
        vector<int> b = g.a;
        bool any = false, ch = true;
        while (ch)
        {
            ch = false;
            rep(r, h) rep(c, w)
            {
                int nr = r + R4[d], nc = c + C4[d];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
                if (b[r * w + c] && !b[nr * w + nc]) b[nr * w + nc] = b[r * w + c], b[r * w + c] = 0, ch = true, any = true;
            }
        }
        bool mv = g.tilt(d);
        CHK(g.a == b);
        CHK(mv == any);
        CHK(!g.tilt(d));
    }
    cout << "ok snippets grid_tilt" << endl;
    return 0;
}
