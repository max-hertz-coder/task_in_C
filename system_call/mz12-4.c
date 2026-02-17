#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

enum
{
    STDIN = 0,
    STDOUT = 1
};

int
main(int argc, char **argv)
{
    if (argc <= 1) {
        return 0;
    }
    pid_t pids[argc - 1];
    int created = 0;
    int error = 0;
    int prev_fd = -1;
    int fd[2];
    for (int i = 1; i < argc; i++) {
        if (i < argc - 1) {
            if (pipe(fd) == -1) {
                error = 1;
                break;
            }
        }
        pid_t pid = fork();
        if (pid == -1) {
            if (i < argc - 1) {
                close(fd[0]);
                close(fd[1]);
            }
            error = 1;
            break;
        } else if (!pid) {
            if (prev_fd != -1) {
                dup2(prev_fd, STDIN);
                close(prev_fd);
            }
            if (i < argc - 1) {
                dup2(fd[1], STDOUT);
                close(fd[0]);
                close(fd[1]);
            }
            execlp(argv[i], argv[i], NULL);
            _exit(1);
        }
        pids[created++] = pid;

        if (prev_fd != -1) {
            close(prev_fd);
        }
        if (i < argc - 1) {
            close(fd[1]);
            prev_fd = fd[0];
        } else {
            prev_fd = -1;
        }
    }
    if (prev_fd != -1) {
        close(prev_fd);
    }
    if (error) {
        for (int i = 0; i < created; i++) {
            kill(pids[i], SIGKILL);
        }
    }
    int status;
    while (created > 0) {
        pid_t w = wait(&status);
        if (w == -1) {
            if (errno == EINTR) {
                continue;
            }
            error = 1;
            break;
        }
        created--;
    }
    return error;
}
