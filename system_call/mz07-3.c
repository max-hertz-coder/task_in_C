#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <stdio.h>

int
main(int argc, char **argv)
{
    if (argc < 3) {
        return 0;
    }
    DIR* dfd_1 = opendir(argv[1]);
    if (!dfd_1) {
        exit(1);
    }
    DIR* dfd_2 = opendir(argv[2]);
    if (!dfd_2) {
        exit(1);
    }
    struct dirent *dd;
    struct dirent *dd_2;
    struct stat stbuf;
    struct stat stbuf_2;
    char path[PATH_MAX];
    char *name;
    char *name_2;
    long long count = 0;
    while((dd = readdir(dfd_1)) != NULL) {
        name = dd->d_name;
        int n = snprintf(path, sizeof(path), "%s/%s", argv[1], name);
        if (n < 0 || n >= sizeof(path)) {
            continue;
        }
        if (!stat(path, &stbuf) && S_ISREG(stbuf.st_mode) && !access(path, W_OK)){
            while ((dd_2 = readdir(dfd_2)) != NULL){
                name_2 = dd_2->d_name;
                if (name == name_2 && stbuf.st_ino == stbuf_2.st_ino) {
                    count += stbuf.st_size;
                }
            }
        }
    }
    printf("%lld\n", count);
    closedir(dfd_1);
    closedir(dfd_2);
    return 0;
}