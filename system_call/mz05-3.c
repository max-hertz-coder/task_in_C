#include <stdio.h>
#include <string.h>

int
parse_rwx_permissions(const char *str)
{
    const char s[10] = "rwxrwxrwx";
    if (!str) {
        return -1;
    }
    int value = 0;
    int len = strlen(str);
    if (len != 1 + (1 << (1 + 1 + 1))) {
        return -1;
    }
    for (int i = 0; i < len; i += 1 + (1 << 1)) {
        if (str[i] == s[0]) {
            value += 1 << (1 + 1);
        } else if (str[i] != '-') {
            return -1;
        }

        if (str[i + 1] == s[1]) {
            value += 1 << 1;
        } else if (str[i + 1] != '-') {
            return -1;
        }

        if (str[i + 1 + 1] == s[1 + 1]) {
            value += 1;
        } else if (str[i + 1 + 1] != '-') {
            return -1;
        }
        value *= (1 << (1 + 1 + 1));
    }
    value /= (1 << (1 + 1 + 1));
    return value;
}
