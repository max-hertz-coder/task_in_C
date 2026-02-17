#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <inttypes.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int
main(int argc, char **argv)
{
    pid_t pid = fork();
    if (pid == -1) {
        return 1;
    }
    if (!pid) {
        int fd_1, fd_2, fd_3;
        if ((fd_1 = open(argv[2], O_RDONLY)) == -1) {
            _exit(42);
        }
        if (dup2(fd_1, STDIN_FILENO) == -1 || close(fd_1) == -1) {
            _exit(42);
        }
        if ((fd_2 = open(argv[3], O_CREAT | O_APPEND | O_WRONLY, 0660)) == -1) {
            _exit(42);
        }
        if (dup2(fd_2, STDOUT_FILENO) == -1 || close(fd_2) == -1) {
            _exit(42);
        }
        if ((fd_3 = open(argv[4], O_CREAT | O_TRUNC | O_WRONLY, 0660)) == -1) {
            _exit(42);
        }
        if (dup2(fd_3, STDERR_FILENO) == -1 || close(fd_3) == -1) {
            _exit(42);
        }
        execlp(argv[1], argv[1], (char *) NULL);
        if (close(fd_1) == -1) {
            _exit(42);
        }
        _exit(42);
    }
    int flag;
    wait(&flag);
    printf("%d\n", flag);
    return 0;
}
