#include <stdio.h>

int
satsum(int v1, int v2)
{
    enum
    {
        SDVIG = ((((((0 == 0) << (0 == 0)) << (0 == 0)) << (0 == 0)) << (0 == 0)) << (0 == 0)) - (0 == 0),
        MY_INT_MIN = (int) (~(unsigned) 0 << SDVIG)
    };
    enum
    {
        MY_INT_MAX = ~MY_INT_MIN
    };

    if (v1 > 0 && v2 > 0) {
        if ((MY_INT_MAX - v1) < v2) {
            return MY_INT_MAX;
        }
        return v1 + v2;
    } else if (v1 < 0 && v2 < 0) {
        if ((MY_INT_MIN - v1) > v2) {
            return MY_INT_MIN;
        }
        return v1 + v2;
    }

    return v1 + v2;
}
