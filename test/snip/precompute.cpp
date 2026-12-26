#include "base.h"
#include "pattern/precompute_0.inc"
void fail(const string &s)
{
    cout << "NG " << s << endl;
    exit(1);
}
int main()
{
    if (emit("best", {4, 10, -2}) != "const ll best[3] = {4,10,-2};")
        fail("fixed");
    rep(it, 2000)
    {
        ll n = rng.rnd(0, 30);
        vll a(n);
        rep(i, n) a[i] = rng.rnd(-1000000000, 1000000000);
        string s = emit("t", a);
        string hd = "const ll t[" + to_string(n) + "] = {";
        if (s.substr(0, hd.size()) != hd || s.substr(s.size() - 2) != "};")
            fail("form");
        string b = s.substr(hd.size(), s.size() - hd.size() - 2);
        vll r;
        stringstream ss(b);
        string w;
        while (getline(ss, w, ','))
            r.push_back(stoll(w));
        if (r != a)
            fail("body");
    }
    cout << "ok" << endl;
}
