#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

enum
{
    MAX_SIZE = 256,
    COUNT_PARAM = 2
};

int
main(int argc, char **argv)
{
    char name[MAX_SIZE];
    char type;
    int success = 0;
    int status;
    pid_t pid;

    for (int i = 1; i < argc; i++) {
        if (sscanf(argv[i], "%c%s", &type, name) != COUNT_PARAM) {
            continue;
        }
        if (type == 'p') {
            while (type == 'p') {
                pid = fork();
                if (pid == 0) {
                    execlp(name, name, (char *) NULL);
                    return -1;
                } else if (pid < 0) {
                    break;
                }
                i++;
                if (i >= argc) {
                    break;
                }
                if (sscanf(argv[i], "%c%s", &type, name) != COUNT_PARAM) {
                    break;
                }
            }
            i--;
            while ((pid = wait(&status)) > 0) {
                if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                    success++;
                }
            }
        } else if (type == 's') {
            pid = fork();
            if (pid == 0) {
                execlp(name, name, (char *) NULL);
                return -1;
            } else if (pid < 0) {
                continue;
            }
            if ((pid = wait(&status)) > 0) {
                if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                    success++;
                }
            }
        }
    }
    printf("%d\n", success);
    return 0;
}
