#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int
main(int argc, char **argv)
{
    int nproc;
    key_t key;
    int32_t maxval;
    if (argc != 4) {
        return 1;
    }
    sscanf(argv[1], "%d", &nproc);
    sscanf(argv[2], "%d", &key);
    sscanf(argv[3], "%d", &maxval);
    int shmid = shmget(key, 3 * sizeof(int), IPC_CREAT | 0600);
    int *val_arr = shmat(shmid, NULL, 0);

    int semid = semget(key, nproc + 1, IPC_CREAT | 0600);
    union semun su;
    struct sembuf sb;
    su.val = 0;
    for (int i = 0; i <= nproc; i++) {
        semctl(semid, i, SETVAL, su);
    }

    int self = 0;
    for (int i = 1; i <= nproc; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            self = i;
            break;
        }
    }
    if (self > 0) {
        for (;;) {
            sb.sem_num = self;
            sb.sem_op = -1;
            sb.sem_flg = 0;
            semop(semid, &sb, 1);

            if (val_arr[2]) {
                break;
            }

            int32_t v = (int32_t) val_arr[0];
            int from = val_arr[1];

            printf("%d %d %d\n", self, (int) v, from);
            fflush(stdout);

            int32_t nv = v + 1;

            if (nv > maxval) {
                val_arr[0] = nv;
                val_arr[1] = self;
                val_arr[2] = 1;

                sb.sem_num = 0;
                sb.sem_op = 1;
                sb.sem_flg = 0;
                semop(semid, &sb, 1);
                break;
            } else {
                int m = nproc;
                int x = (int) (nv % m);
                int t = x;
                t = (t * x) % m;
                t = (t * x) % m;
                t = (t * x) % m;
                int next = t + 1;

                val_arr[0] = nv;
                val_arr[1] = self;

                sb.sem_num = next;
                sb.sem_op = 1;
                sb.sem_flg = 0;
                semop(semid, &sb, 1);
            }
        }

        shmdt(val_arr);
        _exit(0);
    } else {
        val_arr[0] = 0;
        val_arr[1] = 0;
        val_arr[2] = 0;

        sb.sem_num = 1;
        sb.sem_op = 1;
        sb.sem_flg = 0;
        semop(semid, &sb, 1);

        sb.sem_num = 0;
        sb.sem_op = -1;
        sb.sem_flg = 0;
        semop(semid, &sb, 1);

        val_arr[2] = 1;

        for (int i = 1; i <= nproc; i++) {
            sb.sem_num = i;
            sb.sem_op = 1;
            sb.sem_flg = 0;
            semop(semid, &sb, 1);
        }

        for (int i = 0; i < nproc; i++) {
            wait(NULL);
        }

        shmdt(val_arr);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID, su);

        return 0;
    }
}