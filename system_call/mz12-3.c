#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

enum
{
    STDIN = 0,
    STDOUT = 1
};

int
main(int argc, char **argv)
{
    int fd[2];
    if (argc != 6) {
        return 1;
    }
    if (pipe(fd) == -1) {
        return 1;
    }
    pid_t group_pid = fork();
    if (group_pid == -1) {
        close(fd[0]);
        close(fd[1]);
        return 1;
    } else if (group_pid == 0) {
        int status;
        pid_t pid1, pid2;
        close(fd[0]);
        pid1 = fork();
        if (pid1 == -1) {
            close(fd[1]);
            _exit(1);
        } else if (pid1 == 0) {
            int f1 = open(argv[4], O_RDONLY);
            if (f1 < 0) {
                _exit(1);
            }
            if (dup2(f1, STDIN) < 0) {
                close(f1);
                _exit(1);
            }
            close(f1);
            if (dup2(fd[1], STDOUT) < 0) {
                _exit(1);
            }
            close(fd[1]);
            execlp(argv[1], argv[1], NULL);
            _exit(1);
        }
        if (waitpid(pid1, &status, 0) < 0) {
            close(fd[1]);
            _exit(1);
        }
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            pid2 = fork();
            if (pid2 == -1) {
                close(fd[1]);
                _exit(1);
            } else if (pid2 == 0) {
                if (dup2(fd[1], STDOUT) < 0) {
                    _exit(1);
                }
                close(fd[1]);
                execlp(argv[2], argv[2], NULL);
                _exit(1);
            }
            waitpid(pid2, NULL, 0);
        }
        close(fd[1]);
        _exit(0);
    }
    close(fd[1]);
    int fd3 = open(argv[5], O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd3 < 0) {
        close(fd[0]);
        return 1;
    }
    pid_t pid3 = fork();
    if (pid3 == -1) {
        close(fd[0]);
        close(fd3);
        return 1;
    } else if (pid3 == 0) {
        if (dup2(fd[0], STDIN) < 0) {
            _exit(1);
        }
        close(fd[0]);
        if (dup2(fd3, STDOUT) < 0) {
            _exit(1);
        }
        close(fd3);
        execlp(argv[3], argv[3], NULL);
        _exit(1);
    }
    close(fd[0]);
    close(fd3);
    waitpid(group_pid, NULL, 0);
    waitpid(pid3, NULL, 0);
    return 0;
}
