#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <limits.h>
#include <signal.h>

void
handler(int sig)
{
    signal(SIGUSR1, handler);
}

void
child_body(int id, int N, FILE *in, FILE *out, sigset_t *empty_mask, pid_t other_pid, int wait_first)
{
    int n = 0;
    while (n < N) {
        if (wait_first) {
            sigsuspend(empty_mask);
        }
        if (fscanf(in, "%d", &n) != 1) {
            break;
        }
        if (n == N) {
            fprintf(out, "%d\n", n);
            fflush(out);
            kill(other_pid, SIGUSR1);
            break;
        }
        printf("%d %d\n", id, n);
        fflush(stdout);
        n++;
        fprintf(out, "%d\n", n);
        fflush(out);
        kill(other_pid, SIGUSR1);
        wait_first = 1;
    }
    fclose(in);
    fclose(out);
    _exit(0);
}

int
main(int argc, char **argv)
{
    signal(SIGUSR1, handler);
    sigset_t block_mask, empty_mask;
    sigemptyset(&block_mask);
    sigaddset(&block_mask, SIGUSR1);
    sigprocmask(SIG_BLOCK, &block_mask, NULL);
    sigemptyset(&empty_mask);
    int fd[2];
    int N;
    int n;
    pipe(fd);
    FILE *in = fdopen(fd[0], "r");
    FILE *out = fdopen(fd[1], "w");
    int stdout_fd = dup(STDOUT_FILENO);
    if (argc < 2 || sscanf(argv[1], "%d", &N) != 1) {
        return 1;
    }
    n = 0;
    pid_t pid1, pid2;
    if ((pid1 = fork()) == 0) {
        dup2(stdout_fd, STDOUT_FILENO);
        fscanf(in, "%d", &pid2);
        child_body(1, N, in, out, &empty_mask, pid2, 0);
    }
    if ((pid2 = fork()) == 0) {
        dup2(stdout_fd, STDOUT_FILENO);
        child_body(2, N, in, out, &empty_mask, pid1, 1);
    }
    n = 1;
    fprintf(out, "%d\n", pid2);
    fprintf(out, "%d\n", n);
    fflush(out);
    wait(NULL);
    wait(NULL);
    printf("Done\n");
    fclose(in);
    fclose(out);
    return 0;
}
