#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <stdint.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int
main(int argc, char **argv)
{
    if (argc < 2) {
        return 0;
    }
    int count, numb;
    if (sscanf(argv[1], "%d", &count) != 1 || count <= 0) {
        return 0;
    }
    pid_t pid;
    key_t key = ftok(".", 1);
    int semid = semget(key, count, IPC_CREAT | 0666);
    struct sembuf semops;
    semops.sem_flg = 0;
    for (int i = 0; i < count; i++) {
        pid = fork();
        if (pid == 0) {
            setbuf(stdin, NULL);
            while (1) {
                semops.sem_op = -1;
                semops.sem_num = i;
                semop(semid, &semops, 1);
                if (scanf("%d", &numb) != 1) {
                    for (int j = 0; j < count; j++) {
                        semops.sem_op = 1;
                        semops.sem_num = j;
                        semop(semid, &semops, 1);
                    }
                    _exit(0);
                }
                printf("%d %d\n", i, numb);
                fflush(stdout);
                int next = numb % count;
                if (next < 0) {
                    next += count;
                }
                semops.sem_op = 1;
                semops.sem_num = next;
                semop(semid, &semops, 1);
            }
        }
    }
    semops.sem_op = 1;
    semops.sem_num = 0;
    semops.sem_flg = 0;
    semop(semid, &semops, 1);
    while (wait(NULL) >= 0)
        ;
    semctl(semid, 0, IPC_RMID);
    return 0;
}
