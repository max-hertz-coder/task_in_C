#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <stdint.h>
#include <signal.h>

volatile sig_atomic_t bit = 0, success = 0, end = 0;
volatile sig_atomic_t byte = 0, bit_count = 0;
pid_t pid_1 = 0, pid_2 = 0, main_pid = 0;

void
handler(int sig)
{
    if (sig == SIGUSR1) {
        bit = 0;
        success = 1;
    } else if (sig == SIGUSR2) {
        bit = 1;
        success = 1;
    } else if (sig == SIGALRM) {
        if (main_pid == getpid()) {
            if (pid_2 > 0) {
                kill(pid_2, SIGALRM);
            }
        } else {
            success = 1;
        }
    } else if (sig == SIGIO) {
        end = 1;
    }
}

int
main(int argc, char **argv)
{
    signal(SIGUSR1, handler);
    signal(SIGUSR2, handler);
    signal(SIGALRM, handler);
    signal(SIGIO, handler);
    main_pid = getpid();
    int fd;
    if ((pid_1 = fork()) == 0) {
        while (!end) {
            pause();
            if (success) {
                success = 0;
                if (end) {
                    _exit(0);
                }
                byte = (byte << 1) | bit;
                bit_count++;
                if (bit_count == 8) {
                    printf("%c", byte);
                    fflush(stdout);
                    byte = 0;
                    bit_count = 0;
                }
                kill(main_pid, SIGALRM);
            }
        }
        _exit(0);
    }

    if ((pid_2 = fork()) == 0) {
        fd = open(argv[1], O_RDONLY);
        if (fd < 0) {
            _exit(0);
        }
        unsigned char c;
        while (read(fd, &c, sizeof(c)) == 1) {
            for (int i = 7; i >= 0; i--) {
                success = 0;
                if ((c >> i) & 1) {
                    kill(pid_1, SIGUSR2);
                } else {
                    kill(pid_1, SIGUSR1);
                }
                while (!success) {
                    pause();
                }
            }
        }
        kill(pid_1, SIGIO);
        close(fd);
        _exit(0);
    }
    wait(NULL);
    wait(NULL);
    return 0;
}
