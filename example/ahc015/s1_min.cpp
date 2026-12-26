#include "base.h"

int main()
{
    int f[100];
    rep(i, 100) cin >> f[i];
    rep(t, 100)
    {
        int p;
        cin >> p;
        cout << "FBLR"[t % 4] << endl;
    }
    return 0;
}
