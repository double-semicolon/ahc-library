#include "grid/grid.h"
#define CHK(c) if (!(c)) { cout << "NG " << #c << " line " << __LINE__ << endl; return 1; }
int main()
{
    rep(it, 500)
    {
        int h = rng.rnd(1, 8), w = rng.rnd(1, 8), cnt_open = 0;
        vs hw(max(0, h - 1), string(w, '0')), vw(h, string(max(0, w - 1), '0'));
        for (auto &x : hw) for (char &ch : x) if (rng.rnd(5) == 0) ch = '1';
        for (auto &x : vw) for (char &ch : x) if (rng.rnd(5) == 0) ch = '1';
#include "src/grid/grid_0.inc"
        CHK(ds == D[s]);
        if (ds[t] >= 0)
        {
            CHK((int)route.size() == ds[t] && reached == t);
        }
        else
            CHK(route.empty() && reached == s);
        int br = 0;
        if (h > 1 && hw[0][0] == '0') br++;
        if (w > 1 && vw[0][0] == '0') br++;
        CHK(cnt_open == br);
    }
    cout << "ok snippets grid" << lf;
    return 0;
}
