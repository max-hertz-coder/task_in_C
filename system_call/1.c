#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <math.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    char *end_ptr;
    int p = atoi(argv[1]);
    double x0 = strtod(argv[2], &end_ptr);
    double s = strtod(argv[3], &end_ptr);
    int k = atoi(argv[4]);

    int size = p * (k + 1) * sizeof(double);

    key_t key = ftok("/etc/passwd", 'a');
    int shmid = shmget(key, size, IPC_CREAT | 0664);
    int semid = semget(key, p, IPC_CREAT | 0664);

    for (int i = 0; i < p; i++) {
        int init_val = (i == 0) ? 1 : 0;
        semctl(semid, i, SETVAL, init_val);
    }

    for (int i = 0; i < p; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            struct sembuf down = {i, -1, 0};
            semop(semid, &down, 1);

            int shmid_son = shmget(key, size, 0);
            double *arr = (double*)shmat(shmid_son, NULL, 0);

            for (int j = 0; j < k + 1; j++) {
                double val1 = x0 + j * s;
                double val2 = cos((val1 * (i + 1) / p) * M_PI);
                arr[i * (k + 1) + j] = val2;
            }
            shmdt(arr);

            if (i + 1 < p) {
                struct sembuf up = {i + 1, 1, 0};
                semop(semid, &up, 1);
            }
            _exit(0);
        }
    }

    double *arr = (double*)shmat(shmid, NULL, 0);

    while (wait(NULL) > 0) {}

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < k + 1; j++) {
            printf("%.10g ", arr[i * (k + 1) + j]);
        }
        printf("\n");
    }

    shmdt(arr);
    shmctl(shmid, IPC_RMID, NULL);
    shmctl(semid, IPC_RMID, NULL);

    return 0;
}