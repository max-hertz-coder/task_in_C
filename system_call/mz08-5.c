// sum_uid_size.c
#define _XOPEN_SOURCE 700
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    size_t size, cap;
} Vec;

static void vec_push(Vec *v, const char *s) {
    if (v->size == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 16;
        char **nd = realloc(v->data, ncap * sizeof(*nd));
        if (!nd) { perror("realloc"); exit(1); }
        v->data = nd; v->cap = ncap;
    }
    v->data[v->size++] = strdup(s);
}

static void vec_free(Vec *v) {
    for (size_t i = 0; i < v->size; ++i) free(v->data[i]);
    free(v->data);
}

static unsigned long long walk(const char *dir, uid_t target_uid) {
    DIR *d = opendir(dir);
    if (!d) return 0;                 // нет доступа/каталог исчез — просто пропускаем

    struct dirent *de;
    unsigned long long total = 0;
    Vec subdirs = {0};

    while ((de = readdir(d))) {
        if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, "..")) continue;

        char path[PATH_MAX];
        int n = snprintf(path, sizeof(path), "%s/%s", dir, de->d_name);
        if (n < 0 || n >= (int)sizeof(path)) continue; // путь слишком длинный

        struct stat st;
        if (lstat(path, &st) < 0) continue;            // файл мог исчезнуть

        if (S_ISREG(st.st_mode) && st.st_uid == target_uid) {
            total += (unsigned long long)st.st_size;
        } else if (S_ISDIR(st.st_mode)) {
            vec_push(&subdirs, path);                  // запомним и пойдём позже
        }
    }
    closedir(d);                                       // важное: закрыть перед рекурсией

    for (size_t i = 0; i < subdirs.size; ++i) {
        total += walk(subdirs.data[i], target_uid);
    }
    vec_free(&subdirs);
    return total;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dir> <uid>\n", argv[0]);
        return 1;
    }
    char *end = NULL;
    errno = 0;
    unsigned long u = strtoul(argv[2], &end, 10);
    if (errno || !end || *end) {
        fprintf(stderr, "Bad uid: %s\n", argv[2]);
        return 1;
    }
    uid_t uid = (uid_t)u;

    unsigned long long sum = walk(argv[1], uid);
    printf("%llu\n", sum);
    return 0;
}
