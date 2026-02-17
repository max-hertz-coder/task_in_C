#include <stdio.h>
#include <ctype.h>

int
main(void)
{
    char S1[129];
    char S2[129];
    char S3[129];
    int c;
    int ind = 0;
    char a;
    while ((c = getchar()) != -1) {
        a = (char) c;
        if (a == '\n') {
            break;
        } else if (isspace(a)) {
            return 1;
        } else {
            S1[ind] = a;
            ind++;
        }
    }
    if (!ind) {
        return 1;
    }
    ind = 0;
    while ((c = getchar()) != -1) {
        a = (char) c;
        if (a == '\n') {
            break;
        } else if (!isspace(a)) {
            return 1;
        } else {
            S2[ind] = a;
            ind++;
        }
    }
    if (!ind) {
        return 1;
    }
    ind = 0;
    while ((c = getchar()) != -1) {
        a = (char) c;
        if (a == '\n') {
            break;
        } else if (!isspace(a)) {
            return 1;
        } else {
            S2[ind] = a;
            ind++;
        }
    }
    if (!ind) {
        return 1;
    }
    printf("[Host:%s,Login:%s,Password:%s]\n", S1, S2, S3);
    return 0;
}
