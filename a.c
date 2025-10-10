// ReSharper disable CppVariableCanBeMadeConstexpr
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

int main() {
    int* array;
    int shmid;
    int new = 1;
    const char pathname[] = "../a.c";
    key_t key;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }

    // Будем использовать shmem[3], shmem[4] как массив ready, а shmem[5] - как turn
    unsigned long shmem_size = 6 * sizeof(int);
    if ((shmid = shmget(key, shmem_size, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Can\'t create shared memory\n");
            exit(-1);
        }
        if ((shmid = shmget(key, shmem_size, 0)) < 0) {
            printf("Can\'t find shared memory\n");
            exit(-1);
        }
        new = 0;
    }

    if ((array = (int*)shmat(shmid, nullptr, 0)) == (int*)-1) {
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    const int ready = 42;
    const int not_ready = 43;

    const int current_process_index = 3;
    const int other_process_index = 4;

    array[current_process_index] = ready;
    array[5] = 1;
    while (array[other_process_index] == ready && array[5] == 1) {}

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

    array[current_process_index] = not_ready;

    if (shmdt(array) < 0) {
        printf("Can't detach shared memory\n");
        exit(-1);
    }

    return 0;
}
