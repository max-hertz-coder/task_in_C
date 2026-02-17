#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

static int cmp(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a;
    uint64_t y = *(const uint64_t *)b;
    if (x < y) return 1;
    if (x > y) return -1;
    return 0;
}

int main(int argc, char **argv) {
    if (argc <= 1) return 0;

    size_t n = (size_t)(argc - 1);
    uint64_t *arr = calloc(n, sizeof(*arr));
    if (!arr) {
        return 0;
    }

    for (size_t i = 0; i < n; ++i) {
        unsigned long long v = strtoull(argv[i + 1], NULL, 17);
        arr[i] = (uint64_t)v;
    }

    qsort(arr, n, sizeof(*arr), cmp);

    for (size_t i = 0; i < n; ++i) {
        printf("%" PRIu64 "\n", arr[i]);
    }

    free(arr);
    return 0;
}
