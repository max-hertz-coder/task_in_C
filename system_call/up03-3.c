#include <stdio.h>
#include <stdlib.h>
#include <math.h>

enum
{
    MAX_PROC = 100,
    MAX_VALUE = 10000
};

int
main(int argc, char **argv)
{
    long double start_value = 0;
    long double procent;
    long long scaled;
    sscanf(argv[1], "%Lf", &start_value);
    if (start_value < 0) {
        return 0;
    }
    for (int i = 2; i < argc; i++) {
        sscanf(argv[i], "%Lf", &procent);
        procent += MAX_PROC;
        procent /= MAX_PROC;
        start_value *= procent;

        scaled = round(start_value * MAX_VALUE);
        start_value = (long double) scaled / MAX_VALUE;
    }

    printf("%.4Lf\n", start_value);
    return 0;
}
