#include "core/svec.h"

int main()
{
#include "src/core/svec_0.inc"
    if (a.path.size() != 2 || a.path[1] != 8 || len != 2 || b.path[0] != 3 || b.path[1] != 5 || b.score != 8 || a.score != 0)
    {
        cout << "NG" << endl;
        return 1;
    }
    cout << "ok" << endl;
}
