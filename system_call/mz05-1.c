#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

enum{
    KB_SIZE =  1024
};


int
main(int argc, char **argv)
{
    off_t sum_size = 0;
    struct stat stbuf;
    for (int i = 1; i < argc; ++i) {
        if (lstat(argv[i], &stbuf) == 0 && S_ISREG(stbuf.st_mode) && stbuf.st_nlink == 1 && stbuf.st_size % KB_SIZE == 0) {
            sum_size += stbuf.st_size;
        }
    }

    printf("%lld\n", (long long) sum_size);
    return 0;
}
