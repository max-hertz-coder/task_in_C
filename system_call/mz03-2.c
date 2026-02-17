#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

enum
{
    MY_INT_MAX = 2147483647,
    MY_INT_MIN = -2147483648
};

int
main(int argc, char *argv[])
{
    long long sp = 0, sn = 0;
    for (int i = 1; i < argc; i++) {
        char *ep = NULL;
        errno = 0;
        long v = strtol(argv[i], &ep, 10);
        if (ep == argv[i] || *ep != '\0' || errno || v < MY_INT_MIN || v > MY_INT_MAX) {
            return 1;
        }
        if (v > 0) {
            sp += v;
        } else if (v < 0) {
            sn += v;
        }
    }
    printf("%lld\n%lld\n", sp, sn);
    return 0;
}
