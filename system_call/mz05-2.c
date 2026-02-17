#include <stdio.h>
#include <string.h>

enum
{
    MAX_LEN = 10,
    THIRD_BIT = 4,
    SECOND_BIT = 2,
    FIRST_BIT = 1,
    LEN_CLIENT = 3
};

int
print_enable(int d, const char *st)
{
    putchar((d & THIRD_BIT) ? st[0] : '-');
    putchar((d & SECOND_BIT) ? st[1] : '-');
    putchar((d & FIRST_BIT) ? st[2] : '-');
    return 0;
}

int
print_defis(int n)
{
    for (int i = 0; i < n; i++) {
        putchar('-');
    }
    return 0;
}

int
main(int argc, char **argv)
{
    const char st[MAX_LEN] = "rwxrwxrwx";
    for (int i = 1; i < argc; i++) {
        char *s = argv[i];
        int len = strlen(s);
        if (len >= 1 && len <= LEN_CLIENT) {
            int how_mach_z = LEN_CLIENT - len;
            print_defis(how_mach_z * LEN_CLIENT);
            for (int k = 0; k < len; k++) {
                int d = s[k] - '0';
                print_enable(d, st);
            }
            putchar('\n');
        }
    }
    return 0;
}
