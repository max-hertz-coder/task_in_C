#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int
main(int argc, char **argv)
{
    ino_t ino[argc];
    int ind[argc];
    dev_t dev[argc];
    struct stat stbuf;
    int flag = 0, red_flag = 0;
    for (int i = 1; i < argc; i++) {
        red_flag = 0;
        if (stat(argv[i], &stbuf)) {
            continue;
        }
        for (int j = 0; j < flag; j++) {
            if (ino[j] == stbuf.st_ino && dev[j] == stbuf.st_dev) {
                if (strcmp(argv[ind[j]], argv[i]) < 0) {
                    ino[j] = stbuf.st_ino;
                    ind[j] = i;
                }
                red_flag = 1;
                break;
            }
        }
        if (!red_flag) {
            ino[flag] = stbuf.st_ino;
            dev[flag] = stbuf.st_dev;
            ind[flag] = i;
            flag++;
        }
    }

    for (int i = 0; i < flag; i++) {
        for (int j = i + 1; j < flag; j++) {
            if (strcmp(argv[ind[i]], argv[ind[j]]) > 0) {
                int t = ind[i];
                ind[i] = ind[j];
                ind[j] = t;
            }
        }
    }

    for (int j = 0; j < flag; j++) {
        printf("%s\n", argv[ind[j]]);
    }
    return 0;
}
