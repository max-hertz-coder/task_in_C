#include <stdio.h>
#include <limits.h>

typedef char STYPE;
typedef unsigned char UTYPE;

STYPE
bit_reverse(STYPE value)
{
    UTYPE uvalue = (UTYPE) value;
    UTYPE result = 0;
    UTYPE high = 0;
    UTYPE low = 1;
    UTYPE t = 1;
    while (t) {
        high = t;
        t <<= 1;
    }
    while (high) {
        if (uvalue & low) {
            result |= high;
        }
        low <<= 1;
        high >>= 1;
    }
    return (STYPE) result;
}

int main(void) {

    STYPE neg_tests[] = { 0x0, 0x1, 0x2, 0x3, 0x4, 0x80, 0x40, 0xc0, 0x18, 0x4d };
    int ntests = sizeof(neg_tests) / sizeof(neg_tests[0]);

    for (int i = 0; i < ntests; i++) {
        STYPE v = neg_tests[i];
        STYPE r = bit_reverse(v);
        printf("bit_reverse(%d) = %d (0x%X)\n", v, r, (UTYPE)r);
    }

    return 0;
}