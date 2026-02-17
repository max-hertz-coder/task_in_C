#include <stdlib.h>
#include <stddef.h>

static int
cmp_even_odd(const void *lhs, const void *rhs)
{
    const int a = *(const int *) lhs;
    const int b = *(const int *) rhs;

    const int a_even = (a % 2 == 0);
    const int b_even = (b % 2 == 0);

    if (a_even != b_even) {
        return b_even - a_even;
    }

    if (a_even) {
        return (a > b) - (a < b);
    } else {
        return (b > a) - (b < a);
    }
}

void
sort_even_odd(size_t count, int *data)
{
    if (!data || count < 2) {
        return;
    }
    qsort(data, count, sizeof *data, cmp_even_odd);
}
