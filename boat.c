/*
 * ОПИСАНИЕ АЛГОРИТМА
 *
 * На все программы один семафор - S.
 *
 * Сам алгоритм:
 *
 * S = 0
 * write(vacant_seats, N * K)    // инициализация разделяемой памяти, хранящей количество свободных мест
 *
 * A(S, 1)
 * while (1) {
 *     D(S, 1)
 *     if (vacant_seats == 0) {
 *         vacant_seats = 0;
 *         A(S, 1)
 *         if (trips == 0) {
 *             exit
 *         }
 *     }
 *     A(S, 1)
 */

// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include "sem_ops.h"
#include "io.h"

int main(void) {
    int boat_capacity, number_of_trips;
    read_boat_capacity(&boat_capacity);
    read_number_of_trips(&number_of_trips);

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

    if (semctl(sem_id, 0, SETVAL, 0) < 0) {
        perror("Ошибка semctl\n");
        exit(-1);
    }

    int shm_id;
    size_t shmem_size = sizeof(int);
    if ((shm_id = shmget(key, shmem_size, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Не удалось создать блок разделяемой памяти\n");
            exit(-1);
        }

        if ((shm_id = shmget(key, shmem_size, 0)) < 0) {
            printf("Не удалось получить блок разделяемой памяти\n");
            exit(-1);
        }
    }

    int* buf;
    if ((buf = (int*)shmat(shm_id, nullptr, 0)) == (int*)-1) {
        printf("Не удалось прикрепить блок разделяемой памяти\n");
        exit(-1);
    }

    buf[0] = boat_capacity;

    apply_sem_op(sem_id, 1);

    printf("[КАТЕР] Катер на пристани и готов отправиться в путешествие\n");

    while (true) {
        apply_sem_op(sem_id, -1);

        if (buf[0] == 0) {
            printf("[КАТЕР] Все места заняты, отправляюсь в путь\n");
            buf[0] = boat_capacity;
            --number_of_trips;
            apply_sem_op(sem_id, 1);

            if (number_of_trips == 0) {
                printf("[КАТЕР] Путешествия закончились\n");
                if (semctl(sem_id, 0, IPC_RMID) < 0) {
                    printf("Не удалось удалить семафор\n");
                    exit(-1);
                }

                if (shmctl(shm_id, IPC_RMID, nullptr) < 0) {
                    printf("Не удалось удалить блок разделяемой памяти\n");
                    exit(-1);
                }

                return 0;
            }
        }

        apply_sem_op(sem_id, 1);
    }
}
