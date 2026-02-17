#include <stdio.h>

int main() {
    int C[33][33] = {0};
    C[0][0] = 1;
    for (int i = 1; i < 33; i++) {
        C[i][0] = 1;
        for (int j = 1; j < 33; j++) {
            C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
    }

    unsigned int n, k;
    scanf("%u %u", &n, &k);

    if (k > 32) {
        printf("0\n");
        return 0;
    }

    if (n == 0) {
        printf("%d\n", k == 0 ? 1 : 0);
        return 0;
    }

    int ind = 0;
    while ((n >> ind) != 0) {
        ind++;
    }
    ind--;

    if (ind + 1 < k) {
        printf("0\n");
        return 0;
    }

    int res = 0;
    if (k + 1 <= 32) {
        res = C[ind][k + 1];
    }

    ind--;

    while (ind >= 0) {
        int current_bit = (n >> ind) & 1;
        int not_bit = current_bit ^ 1;

        k -= not_bit;

        if (k < 0) {
            break;
        }

        if (current_bit) {
            if (k == 0) {
                res++;
            } else if (ind >= k) {
                res += C[ind][k];
            }
        }

        ind--;
    }

    if (k == 0) {
        res++;
    }

    printf("%d\n", res);

    return 0;
}
