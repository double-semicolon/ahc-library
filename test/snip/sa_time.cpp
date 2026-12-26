#include "base.h"
int main()
{
    double lastp = -1;
    ll calls = 0;
    bool bad = false;
    auto work = [&](double pr)
    {
        if (pr < lastp || pr < 0 || pr >= 1) bad = true;
        lastp = pr;
        calls++;
    };
    while (timer.ms() < 30) {}
    double TL = timer.ms() + 100;
    double t = timer.ms();
#include "pattern/sa_time_0.inc"
    double e = timer.ms() - t;
    if (bad) return cout << "NG pr" << endl, 1;
    if (calls != it || it < 256) return cout << "NG it" << endl, 1;
    if (e < 100 || e > 3000) return cout << "NG time " << e << endl, 1;
    if (ST < 30 || lastp <= 0) return cout << "NG prog " << lastp << endl, 1;
    cout << "ok" << endl;
    return 0;
}
