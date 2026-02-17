#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

int
main()
{
    int fd[2];
    pipe(fd);
    int a;
    pid_t pid1 = fork();
    if (pid1 == -1) {
        return 1;
    }
    if (!pid1) {
        pid_t pid2 = fork();
        if (pid2 == -1) {
            _exit(1);
        }
        if (!pid2) {
            long long int sum = 0;
            if (close(fd[1]) == -1) {
                _exit(1);
            }
            unsigned int r;
            while ((r = read(fd[0], &a, sizeof(a))) == sizeof(a)) {
                sum += a;
            }
            if (r == -1) {
                _exit(1);
            }
            if (close(fd[0]) == -1) {
                _exit(1);
            }
            printf("%lld\n", sum);
            fflush(stdout);
            _exit(0);
        }
        if (close(fd[0]) == -1) {
            _exit(1);
        }
        if (close(fd[1]) == -1) {
            _exit(1);
        }
        wait(NULL);
        _exit(0);
    }
    if (close(fd[0]) == -1) {
        _exit(1);
    }
    unsigned int w;
    while (scanf("%d", &a) == 1) {
        w = write(fd[1], &a, sizeof(int));
        if (w == -1) {
            return 1;
        }
    }
    if (close(fd[1]) == -1) {
        _exit(1);
    }
    wait(NULL);
    return 0;
}
