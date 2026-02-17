#include <stdlib.h>

static int
cmp_even(const void *lhs, const void *rhs)
{
    const int a = *(const int *) lhs;
    const int b = *(const int *) rhs;

    if (a < b) {
        return -1;
    } else if (a > b) {
        return 1;
    } else {
        return 0;
    }
    return 0;
}

static int
cmp_odd(const void *lhs, const void *rhs)
{
    return cmp_even(rhs, lhs);
}

void
sort_even_odd(size_t count, int *data)
{
    if (count == 0 || data == NULL) {
        return;
    } else {
        size_t even = 0, odd = 0;

        for (size_t i = 0; i < count; i++) {
            if (data[i] % 2 == 0) {
                even++;
            } else {
                odd++;
            }
        }
        int *even_array = even ? calloc(even, sizeof(int)) : NULL;
        int *odd_array = odd ? calloc(odd, sizeof(int)) : NULL;
        size_t ei = 0, oi = 0;
        for (size_t i = 0; i < count; i++) {
            if ((data[i] & 1) == 0) {
                even_array[ei++] = data[i];
            } else {
                odd_array[oi++] = data[i];
            }
        }

        if (even > 0) {
            qsort(even_array, even, sizeof *even_array, cmp_even);
        }
        if (odd > 0) {
            qsort(odd_array, odd, sizeof *odd_array, cmp_odd);
        }

        size_t k = 0;
        for (size_t i = 0; i < even; i++) {
            data[k++] = even_array[i];
        }
        for (size_t i = 0; i < odd; i++) {
            data[k++] = odd_array[i];
        }

        free(even_array);
        free(odd_array);
    }
}
