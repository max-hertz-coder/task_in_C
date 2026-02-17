#include <stdlib.h>
#include <sys/types.h>
#include <string.h>

struct s1
{
    char f1;
    long long f2;
    char f3;
};

struct s2
{
    long long f2;
    char f1;
    char f3;
};

size_t
compactify(void *ptr, size_t size)
{
    if (size == 0) {
        return 0;
    }
    size_t n = size / sizeof(struct s1);
    struct s1 *old = (struct s1 *) ptr;
    struct s2 *new = (struct s2 *) ptr;
    char t1;
    for (int i = 0; i < n; i++) {
        t1 = old[i].f1;
        new[i].f2 = old[i].f2;
        new[i].f1 = t1;
        new[i].f3 = old[i].f3;
    }
    return n * sizeof(struct s2);
}
