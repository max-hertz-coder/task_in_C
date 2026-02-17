#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

static void read_and_print(int fd, char who)
{
    time_t now;
    struct tm tt;

    if (read(fd, &now, sizeof(now)) != sizeof(now))
        _exit(0);

    localtime_r(&now, &tt);

    switch (who) {
    case 'D':
        printf("D:%02d\n", tt.tm_mday);
        break;
    case 'M':
        printf("M:%02d\n", tt.tm_mon + 1);
        break;
    case 'Y':
        printf("Y:%04d\n", tt.tm_year + 1900);
        break;
    default:
        _exit(0);
    }

    fflush(stdout);
}

int main(void)
{
    int fd[2];
    pipe(fd);
    time_t now;
    if (!fork()) {
        if (!fork()) {
            if (!fork()) {
                now = time(NULL);
                close(fd[0]);
                write(fd[1], &now, sizeof(now));
                write(fd[1], &now, sizeof(now));
                write(fd[1], &now, sizeof(now));
                close(fd[1]);
                _exit(0);
            }
            close(fd[1]);
            wait(NULL);
            read_and_print(fd[0], 'D');
            close(fd[0]);
            _exit(0);
        }
        close(fd[1]);
        wait(NULL);
        read_and_print(fd[0], 'M');
        close(fd[0]);
        _exit(0);
    }

    close(fd[1]);
    wait(NULL);
    read_and_print(fd[0], 'Y');
    close(fd[0]);
    return 0;
}
