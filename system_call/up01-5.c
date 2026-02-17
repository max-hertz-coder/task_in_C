#include <stdio.h>

enum
{
    MAX_VALUE = 10,
    MIN_VALUE = 0,
    ARRAY_LEN = 9
};

static void
rec(int n, int pos, int perm[], int used[])
{
    if (pos == n) {
        for (int i = 0; i < n; i++) {
            printf("%d", perm[i]);
        }
        printf("\n");
        return;
    } else {
        for (int j = 1; j <= n; j++) {
            if (!used[j - 1]) {
                used[j - 1] = 1;
                perm[pos] = j;
                rec(n, pos + 1, perm, used);
                used[j - 1] = 0;
            }
        }
    }
    return;
}

int
main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    } else if (n <= MIN_VALUE || n >= MAX_VALUE) {
        return 0;
    } else {
        int array[ARRAY_LEN];
        int used[ARRAY_LEN] = {};
        rec(n, 0, array, used);
        return 0;
    }
}
