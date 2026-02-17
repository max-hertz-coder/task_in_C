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

volatile sig_atomic_t sigint_flag = 0, sigterm_flag = 0;

void
handler(int sig)
{
    if (sig == SIGINT) {
        sigint_flag = 1;
    } else {
        sigterm_flag = 1;
    }
}

int
prost(int N)
{
    if (N < 2) {
        return 0;
    }
    for (int i = 2; (long long) i * i <= N; i++) {
        if (N % i == 0) {
            return 0;
        }
    }
    return 1;
}

int
main(void)
{
    int low, high;
    if (scanf("%d %d", &low, &high) != 2) {
        return 1;
    }
    printf("%d\n", getpid());
    fflush(stdout);
    signal(SIGINT, handler);
    signal(SIGTERM, handler);
    int last_prost = 0;
    int sigint_count = 0;
    for (int i = low; i < high; i++) {
        if (sigterm_flag) {
            return 0;
        }
        if (sigint_flag) {
            sigint_flag = 0;
            sigint_count++;
            if (sigint_count >= 4) {
                return 0;
            }
            printf("%d\n", last_prost);
            fflush(stdout);
        }
        if (prost(i)) {
            last_prost = i;
        }
    }
    printf("-1\n");
    fflush(stdout);
    return 0;
}
