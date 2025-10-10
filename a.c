// ReSharper disable CppVariableCanBeMadeConstexpr
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

int main() {
    int* array;
    int shmid, semid;
    int new = 1;
    const char pathname[] = "../a.c";
    key_t key;
    struct sembuf sem_op;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can't generate key\n");
        exit(-1);
    }

    unsigned long shmem_size = 3 * sizeof(int);
    if ((shmid = shmget(key, shmem_size, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Can't create shared memory\n");
            exit(-1);
        }
        if ((shmid = shmget(key, shmem_size, 0)) < 0) {
            printf("Can't find shared memory\n");
            exit(-1);
        }
        new = 0;
    }

    if ((semid = semget(key, 1, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Can't create semaphore\n");
            exit(-1);
        }

        if ((semid = semget(key, 1, 0)) < 0) {
            printf("Can't find semaphore set\n");
            exit(-1);
        }
    }

    semctl(semid, 0, SETVAL, 1);

    if ((array = (int*)shmat(shmid, nullptr, 0)) == (int*)-1) {
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    sem_op.sem_num = 0;
    sem_op.sem_op = -1;
    sem_op.sem_flg = 0;
    if (semop(semid, &sem_op, 1) < 0) {
        printf("Can't lock semaphore\n");
        exit(-1);
    }

    if (new) {
        array[0] = 1;
        array[1] = 0;
        array[2] = 1;
    } else {
        array[0] += 1;
        for (long i = 0; i < 2000000000L; i++) {}
        array[2] += 1;
    }

    printf("Program 1 was spawn %d times, program 2 - %d times, total - %d times\n",
           array[0], array[1], array[2]);

    sem_op.sem_op = 1;
    if (semop(semid, &sem_op, 1) < 0) {
        printf("Can't unlock semaphore\n");
        exit(-1);
    }

    if (shmdt(array) < 0) {
        printf("Can't detach shared memory\n");
        exit(-1);
    }

    return 0;
}
