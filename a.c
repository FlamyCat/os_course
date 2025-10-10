// ReSharper disable CppVariableCanBeMadeConstexpr
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int semaphore_id; // IPC descriptor for an array of IPC semaphores
    const char pathname[] = "../a.c"; // The file name used to generate the key.
    // A file with this name must exist in the current directory
    key_t key; // IPC key
    struct sembuf my_buf; // Structure for specifying operations on a semaphore.

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }
    //
    // Try to access by key the array of semaphores, if it exists,
    // or create it from a single semaphore if it does not exist yet,
    // with read & write access for all users.
    //
    if ((semaphore_id = semget(key, 1, 0666 | IPC_CREAT)) < 0) {
        printf("Can\'t create semaphore set\n");
        exit(-1);
    }
    //
    // Perform operation D(semid1,1) on the semaphore array.
    // But first fill in the structure. The flag, as usual, is set to 0.
    // The semaphore array consists of one semaphore with number 0.
    // The opcode is -1.
    //
    my_buf.sem_num = 0;
    my_buf.sem_op = -5;
    my_buf.sem_flg = 0;

    if (semop(semaphore_id, &my_buf, 1) < 0) {
        printf("Can\'t wait for condition\n");
        exit(-1);
    }

    printf("The condition is present\n");
    if (semctl(semaphore_id, 1, IPC_RMID) == -1) {
        perror("Failed to dispose semaphore\n");
        exit(1);
    }
    return 0;
}
