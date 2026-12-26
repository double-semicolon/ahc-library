#include "base.h"
#include "pattern/profile_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
#include "pattern/profile_1.inc"
    if (it < 256)
        fail("iter");
    if (cur != calc())
        fail("score");
    rep(k, 3) if (prof.cnt[k] == 0 || prof.tot[k] < 0) fail("cnt");
    if (prof.cnt[0] != prof.cnt[1] || prof.cnt[1] != prof.cnt[2])
        fail("pair");
    if (prof.cnt[0] != (it + 15) / 16)
        fail("sample");
    if (prof.cnt[3] != 0)
        fail("unused");
    vll q = p;
    sort(q.begin(), q.end());
    rep(i, n) if (q[i] != i) fail("perm");
    cout << "ok" << endl;
}
