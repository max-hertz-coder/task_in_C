#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <inttypes.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int
check(const char *cmd)
{
    int flag;
    pid_t pid = fork();
    if (pid == -1) {
        return 1;
    }
    if (pid == 0) {
        execlp(cmd, cmd, NULL);
        _exit(1);
    }
    wait(&flag);
    return WIFEXITED(flag) && WEXITSTATUS(flag) == 0;
}

int
main(int argc, char **argv)
{
    return !((check(argv[1]) || check(argv[2])) && check(argv[3]));
}
