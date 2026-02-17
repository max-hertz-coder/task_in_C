#include <stdio.h>
#include <inttypes.h>

int
main(void)
{
    __int128 acc = 0;
    int64_t x;

    while (scanf("%" SCNd64, &x) == 1) {
        acc += x;
    }

    int64_t ans = (int64_t)acc;
    printf("%" PRId64 "\n", ans);
    return 0;
}
