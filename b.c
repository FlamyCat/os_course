// ReSharper disable CppVariableCanBeMadeConstexpr
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int sem_id;
    const char pathname[] = "../a.c";
    key_t key;
    struct sembuf my_buf;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }

    if ((sem_id = semget(key, 1, 0666 | IPC_CREAT)) < 0) {
        printf("Can\'t create semaphore set\n");
        exit(-1);
    }
    //
    // Perform operation A(semid1,1) on the semaphore array.
    // But first fill in the structure. The flag, as usual, is set to 0.
    // The semaphore array consists of one semaphore with number 0.
    // The opcode is 1.
    //
    my_buf.sem_num = 0;
    my_buf.sem_op = 1;
    my_buf.sem_flg = 0;

    if (semop(sem_id, &my_buf, 1) < 0) {
        printf("Can\'t add 1 to semaphore\n");
        exit(-1);
    }

    printf("The condition is present\n");
    if (semctl(sem_id, 1, IPC_RMID) == -1) {
        perror("Failed to dispose semaphore\n");
        exit(1);
    }
    return 0;
}
