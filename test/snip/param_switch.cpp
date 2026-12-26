#include "base.h"
#include "pattern/param_switch_0.inc"

int main()
{
    putenv((char*)"MODE=");
    putenv((char*)"DEP=");
    if (getenv("MODE") || getenv("DEP")) return cout << "NG env" << endl, 1;
    rep(n, 10, 41) rep(t, n, 6 * n + 1)
    {
        Conf c = make_conf(n, t);
        if (c.mode != (n < 22 ? 1 : 0) || c.dep != t) return cout << "NG default " << n << " " << t << endl, 1;
    }
    putenv((char*)"MODE=2");
    ll full = 0, cut = 0;
    rep(n, 10, 41) rep(t, n, 6 * n + 1)
    {
        Conf c = make_conf(n, t);
        if (c.mode != 2 || c.dep < 1 || c.dep > t) return cout << "NG range " << n << " " << t << endl, 1;
        if (c.dep < t && 4 * t * (c.dep + 1) * n * n <= 3000000) return cout << "NG small " << n << " " << t << endl, 1;
        if (c.dep > 1 && 4 * t * c.dep * n * n > 3000000) return cout << "NG big " << n << " " << t << endl, 1;
        (c.dep == t ? full : cut)++;
    }
    if (full == 0 || cut == 0) return cout << "NG mix" << endl, 1;
    putenv((char*)"MODE=0");
    putenv((char*)"DEP=7");
    Conf c = make_conf(10, 50);
    if (c.mode != 0 || c.dep != 7) return cout << "NG override" << endl, 1;
    putenv((char*)"MODE=1");
    c = make_conf(40, 50);
    if (c.mode != 1 || c.dep != 7) return cout << "NG override2" << endl, 1;
    cout << "ok" << endl;
    return 0;
}
