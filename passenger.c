/*
 * ОПИСАНИЕ АЛГОРИТМА
 *
 * while (1) {
 *     D(S, 1)
 *     if (vacant_seats != 0) {
 *         --vacant_seats
 *         A(S, 1)
 *         exit
 *     }
 *
 *     A(S, 1)
 */

// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>

#include "sem_ops.h"

int main() {
    const char path[] = "../boat.c";

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        printf("Не удалось получить ключ\n");
        exit(-1);
    }

    int sem_id;
    if ((sem_id = semget(key, 1, 0666 | IPC_CREAT)) < 0) {
        printf("Не удалось получить набор семафоров\n");
        exit(-1);
    }

    int shm_id;
    size_t shm_size = sizeof(int);
    if ((shm_id = shmget(key, shm_size, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Не удалось создать блок разделяемой памяти\n");
            exit(-1);
        }

        if ((shm_id = shmget(key, shm_size, 0)) < 0) {
            printf("Не удалось найти блок разделяемой памяти\n");
            exit(-1);
        }
    }

    int* buf;
    if ((buf = (int*)shmat(shm_id, nullptr, 0)) == (int*)-1) {
        printf("Не удалось прикрепить разделяемую память\n");
        exit(-1);
    }

    const pid_t passenger_pid = getpid();
    printf("[ПАССАЖИР %d] Прибыл на пристань. Жду возможности подняться на борт\n", passenger_pid);

    while (true) {
        apply_sem_op(sem_id, -1);
        if (buf[0] > 0) {
            printf("[ПАССАЖИР %d] Поднимаюсь на борт!\n", passenger_pid);
            --buf[0];
            apply_sem_op(sem_id, 1);

            break;
        }

        printf("[ПАССАЖИР %d] Все места заняты, жду\n", passenger_pid);
        apply_sem_op(sem_id, 1);
    }
}
