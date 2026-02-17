#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int
main(void)
{

    pid_t root = getpid();
    int N;
    while (scanf("%d", &N) == 1) {
        int flag, status;
        flag = fork();
        if (flag == -1) {
            printf("-1\n");
            fflush(stdout);
            if (getpid() == root) {
                exit(0);
            } else {
                exit(1);
            }
        } else if (flag == 0) {
            continue;
        } else {
            wait(&status);
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                printf("%d\n", N);
                fflush(stdout);
                exit(0);
            } else {
                if (getpid() == root) {
                    exit(0);
                } else {
                    exit(1);
                }
            }
        }
    }
    _exit(0);
}
