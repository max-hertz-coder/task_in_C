#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

void
wait_read(int fd1, int fd0, time_t *now, struct tm *tt)
{
    wait(NULL);
    close(fd1);
    read(fd0, now, sizeof(*now));
    localtime_r(now, tt);
}

void
finish(int fd0)
{
    fflush(stdout);
    close(fd0);
    _exit(0);
}

int
main()
{
    int fd[2];
    pipe(fd);
    time_t now;
    struct tm tt;
    if (!fork()) {
        if (!fork()) {
            if (!fork()) {
                close(fd[0]);
                now = time(NULL);
                write(fd[1], &now, sizeof(now));
                write(fd[1], &now, sizeof(now));
                write(fd[1], &now, sizeof(now));
                close(fd[1]);
                _exit(0);
            }
            wait_read(fd[1], fd[0], &now, &tt);
            printf("D:%02d\n", tt.tm_mday);
            finish(fd[0]);
        }
        wait_read(fd[1], fd[0], &now, &tt);
        printf("M:%02d\n", tt.tm_mon + 1);
        finish(fd[0]);
    }
    wait_read(fd[1], fd[0], &now, &tt);
    printf("Y:%04d\n", tt.tm_year + 1900);
    finish(fd[0]);
}
