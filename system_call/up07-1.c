#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int
main(void)
{
    char x_str[65];
    while (scanf(" %64s", x_str) != EOF) {
        __int128 v = 0;
        for (int i = 0; x_str[i] != '\0'; i++) {
            int d = 0;
            if (x_str[i] == '1') {
                d = 1;
            } else if (x_str[i] == 'a') {
                d = -1;
            } else {
                d = 0;
            }
            v = v * 3 + d;
        }
        if (v < ( __int128)LLONG_MIN || v > ( __int128)LLONG_MAX) {
            printf("18446744073709551616\n");
        } else {
            printf("%lld\n", (long long)v);
        }
    }
    return 0;
}
