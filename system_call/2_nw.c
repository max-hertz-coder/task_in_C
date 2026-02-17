#include <stdio.h>

int
main(void)
{
    int N;

    if (scanf("%d", &N) != 1) {
        return 1;
    } else if (N < 2 || N >= 2000) {
        return 1;
    } else {
        for (int c = 0; c < N; c++) {
            for (int a = 1; a < N; a++) {
                long long base = a % N;
                long long exp = N - 2;
                long long inv = 1;

                while (exp) {
                    if (exp & 1) {
                        inv = (inv * base) % N;
                    }
                    base = (base * base) % N;
                    exp >>= 1;
                }

                int b = (int) ((1LL * c * inv) % N);

                if (a < N - 1) {
                    printf("%d ", b);
                } else {
                    printf("%d", b);
                }
            }
            printf("\n");
        }
    }

    return 0;
}
