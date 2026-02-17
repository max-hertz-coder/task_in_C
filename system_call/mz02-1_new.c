#include <stdio.h>

enum
{
    MAX_SIZE = 129,
};

int
main(void)
{
    char S1[MAX_SIZE];
    char S2[MAX_SIZE];
    char S3[MAX_SIZE];

    if (scanf("%s", S1) != 1) {
        return 1;
    }

    if (scanf("%s", S2) != 1) {
        return 1;
    }

    if (scanf("%s", S3) != 1) {
        return 1;
    }
    printf("[Host:%s,Login:%s,Password:%s]\n", S1, S2, S3);
    return 0;
}
