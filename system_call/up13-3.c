#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <limits.h>

pid_t
run_from_file(const char *filename, char *name)
{
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        return -1;
    }
    int pos = 0;
    ssize_t n;
    while ((n = read(fd, name + pos, 1)) == 1) {
        if (name[pos] == '\n') {
            break;
        }
        pos++;
        if (pos >= NAME_MAX) {
            break;
        }
    }
    if (n == -1 || pos == 0) {
        close(fd);
        return -1;
    }
    if (close(fd) == -1) {
        return -1;
    }
    name[pos] = '\0';
    pid_t pid = fork();
    if (pid == 0) {
        execlp(name, name, NULL);
        _exit(1);
    }
    return pid;
}

int
main(int argc, char **argv)
{
    int count = 0;
    int N;
    sscanf(argv[1], "%d", &N);
    char name[NAME_MAX + 1];
    int status;
    pid_t pid;
    for (int i = 2; i < N + 2 && i < argc; i++) {
        pid = run_from_file(argv[i], name);
        if (pid == -1) {
            continue;
        }
    }
    while (1) {
        pid = wait(&status);
        if (pid == -1) {
            break;
        }
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            count++;
        }
    }
    for (int i = N + 2; i < argc; i++) {
        pid = run_from_file(argv[i], name);
        if (pid == -1) {
            continue;
        }
        if (wait(&status) > 0) {
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                count++;
            }
        }
    }
    printf("%d\n", count);
    return 0;
}
