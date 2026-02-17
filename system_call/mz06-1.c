#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <limits.h>

enum
{
    MIN_LEN = 4
};

int
main(int argc, char **argv)
{
    DIR *d = opendir(argv[1]);
    if (!d) {
        exit(1);
    }
    struct dirent *dd;
    char *name;
    char path[PATH_MAX];
    int count = 0;
    int len;
    struct stat stbuf;
    while ((dd = readdir(d)) != NULL) {
        name = dd->d_name;
        int n = snprintf(path, sizeof(path), "%s/%s", argv[1], name);
        if (n < 0 || n >= sizeof(path)) {
            continue;
        }
        if (!stat(path, &stbuf) && S_ISREG(stbuf.st_mode) && !access(path, X_OK)) {
            len = strlen(name);
            if (len >= MIN_LEN && name[len - 4] == '.' && name[len - 3] == 'e') {
                if (name[len - 2] == 'x' && name[len - 1] == 'e') {
                    count++;
                }
            }
        }
    }
    closedir(d);
    printf("%d\n", count);
    return 0;
}
