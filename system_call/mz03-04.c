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
    double start_value = 0;
    double procent;
    long long scaled;
    char *endptr;

    if (argc < 2) {
        return 0;
    }

    start_value = strtod(argv[1], &endptr);
    if (start_value < 0) {
        return 0;
    }
    for (int i = 2; i < argc; i++) {
        procent = strtod(argv[i], &endptr);
        procent += MAX_PROC;
        procent /= MAX_PROC;
        start_value *= procent;

        scaled = llround(start_value * MAX_VALUE);
        start_value = (double) scaled / MAX_VALUE;
    }

    printf("%.4f\n", start_value);
    return 0;
}
