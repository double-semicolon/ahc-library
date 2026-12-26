#include "sa/sa.h"
int main()
{
    {
        Sa sa(1e18, 2, 2);
        if ((ll)Sa::lg.size() != Sa::LN) return cout << "NG size" << endl, 1;
        double s = 0;
        for (double v : Sa::lg)
        {
            if (!(v < 0)) return cout << "NG sign" << endl, 1;
            s += v;
        }
        if (abs(s / Sa::LN + 1) > 1e-3) return cout << "NG mean " << s / Sa::LN << endl, 1;
        sa.lim = 4 * Sa::LN;
        ll c = 0, c0 = 0, n = 0, c3 = 0;
        while (sa.next())
        {
            n++;
            if (sa.T != 2) return cout << "NG T" << endl, 1;
            if (sa.ok(-1.0)) c++;
            if (sa.ok(-6.0)) c3++;
            if (sa.ok(0) && sa.ok(5) && sa.ok(0.0)) c0++;
            if (sa.ok(-1.0) != (-1.0 >= sa.th())) return cout << "NG th" << endl, 1;
            if (sa.th() > 0) return cout << "NG th sign" << endl, 1;
        }
        if (n != 4 * Sa::LN || sa.it != n) return cout << "NG count " << n << endl, 1;
        if (c0 != n) return cout << "NG nonneg" << endl, 1;
        if (abs((double)c / n - exp(-0.5)) > 1e-3) return cout << "NG rate " << (double)c / n << endl, 1;
        if (abs((double)c3 / n - exp(-3.0)) > 1e-3) return cout << "NG rate3 " << (double)c3 / n << endl, 1;
    }
    {
        Sa sa(1e18, 100, 1);
        sa.lim = 1000;
        sa.skip = 0;
        ll n = 0;
        while (sa.next())
        {
            double e = 100 * pow(0.01, n / 1000.0);
            if (abs(sa.T - e) > 1e-9 || abs(sa.p - n / 1000.0) > 1e-12) return cout << "NG exp temp" << endl, 1;
            n++;
        }
        if (n != 1000) return cout << "NG lim " << n << endl, 1;
    }
    {
        Sa sa(1e18, 100, 1);
        sa.lim = 1000;
        sa.skip = 0;
        sa.lin = true;
        ll n = 0;
        while (sa.next())
        {
            double e = 100 - 99 * n / 1000.0;
            if (abs(sa.T - e) > 1e-9) return cout << "NG lin temp" << endl, 1;
            n++;
        }
        if (n != 1000) return cout << "NG lim2 " << n << endl, 1;
    }
    {
        Sa sa(1e18, 5, 1);
        sa.lim = 1000;
        ll n = 0;
        while (sa.next()) n++;
        if (n != 1024) return cout << "NG round " << n << endl, 1;
    }
    {
        double t = timer.ms();
        Sa sa(t + 100, 10, 1);
        double last = -1, lastT = 1e18;
        ll n = 0;
        while (sa.next())
        {
            n++;
            if (sa.p < last || sa.p < 0 || sa.p >= 1) return cout << "NG p" << endl, 1;
            if (sa.T > lastT + 1e-12 || sa.T > 10 + 1e-9 || sa.T < 1 - 1e-9) return cout << "NG T range" << endl, 1;
            last = sa.p, lastT = sa.T;
        }
        double e = timer.ms() - t;
        if (e < 100 || e > 3000) return cout << "NG time " << e << endl, 1;
        if (n < 256) return cout << "NG few " << n << endl, 1;
    }
    {
        Sa sa(timer.ms() - 1, 10, 1);
        if (sa.next()) return cout << "NG past" << endl, 1;
        if (sa.it != 0) return cout << "NG past it" << endl, 1;
    }
    {
        Sa sa(1e18, 3, 3);
        sa.lim = 1 << 20;
        ll up = 0, dn = 0;
        while (sa.next())
        {
            ll d = -(ll)rng.rnd(10);
            if (sa.ok(d)) up++;
            else dn++;
        }
        double e = 0;
        rep(k, 10) e += exp(-k / 3.0) / 10;
        if (abs((double)up / (up + dn) - e) > 5e-3) return cout << "NG int rate" << endl, 1;
    }
    cout << "ok" << endl;
    return 0;
}
