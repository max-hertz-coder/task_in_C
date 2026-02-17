#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdio.h>
#include <limits.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

static char base_dir[PATH_MAX];

void
normalize_path(char *buf)
{
    if (buf == NULL) {
        return;
    }

    int old = 0;
    int new_ = 0;

    if (buf[0] == '\0') {
        return;
    }

    while (buf[old] != '\0') {
        if (buf[old] == '.' && (old == 0 || buf[old - 1] == '/')) {
            if (buf[old + 1] == '/' || buf[old + 1] == '\0') {
                old += 1;
                if (buf[old] == '/') {
                    old++;
                }
                continue;
            }
            if (buf[old + 1] == '.' && (buf[old + 2] == '/' || buf[old + 2] == '\0')) {
                if (new_ > 0) {
                    new_--;
                    while (new_ > 0 && buf[new_ - 1] != '/') {
                        new_--;
                    }
                }
                old += 2;
                if (buf[old] == '/') {
                    old++;
                }
                continue;
            }
        }
        buf[new_++] = buf[old++];
    }

    buf[new_] = '\0';

    if (new_ > 1 && buf[new_ - 1] == '/') {
        buf[new_ - 1] = '\0';
    }
    return;
}

void
readir(const char *path, int depth, ssize_t max_size)
{
    if (depth > 4) {
        return;
    }
    DIR *drd = opendir(path);
    if (!drd) {
        return;
    }
    char path_full[PATH_MAX];
    struct dirent *dd;
    struct stat stbuf;

    while ((dd = readdir(drd))) {
        if (!strcmp(dd->d_name, ".") || !strcmp(dd->d_name, "..")) {
            continue;
        }
        int n = snprintf(path_full, sizeof(path_full), "%s/%s", path, dd->d_name);
        if (n < 0 || n >= sizeof(path_full)) {
            continue;
        }
        normalize_path(path_full);
        if (lstat(path_full, &stbuf) == 0) {
            if (S_ISREG(stbuf.st_mode)) {
                if (!access(path_full, R_OK) && stbuf.st_size <= max_size) {
                    const char *otn_path = path_full;
                    int len = strlen(base_dir);

                    if (strncmp(path_full, base_dir, len) == 0) {
                        if (path_full[len] == '/') {
                            otn_path = path_full + len + 1;
                        } else if (path_full[len] == '\0') {
                            otn_path = path_full + len;
                        }
                    }
                    printf("%s\n", otn_path);
                }
            } else if (S_ISDIR(stbuf.st_mode)) {
                readir(path_full, depth + 1, max_size);
            }
        }
    }
    closedir(drd);
}

int
main(int argc, char **argv)
{
    if (argc < 3) {
        return 0;
    }
    ssize_t max_size = strtoull(argv[2], NULL, 10);
    strncpy(base_dir, argv[1], sizeof(base_dir));
    base_dir[sizeof(base_dir) - 1] = '\0';
    size_t len = strlen(base_dir);
    while (len > 1 && base_dir[len - 1] == '/') {
        base_dir[--len] = '\0';
    }
    int depth = 1;
    readir(argv[1], depth, max_size);
    return 0;
}
