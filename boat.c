// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include "sem_ops.h"

void read_capacity(int* boat_capacity) {
    printf("Введите количество мест в катере: ");
    if (scanf("%d", boat_capacity) < 1) {
        printf("Не удалось прочитать количество мест в катере\n");
        exit(-1);
    }
}

void read_number_of_trips(int* number_of_trips) {
    printf("Введите количество путешествий: ");
    if (scanf("%d", number_of_trips) < 1) {
        printf("Не удалось прочитать количество поездок\n");
        exit(-1);
    }
}

int main(void) {
    int boat_capacity, number_of_trips;
    read_capacity(&boat_capacity);
    read_number_of_trips(&number_of_trips);

    const char path[] = "/tmp";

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

    while (true) {
        apply_sem_op(sem_id, -1);

        if (buf[0] == 0) {
            printf("[КАТЕР] Все места заняты, отправляюсь в путь\n");
            buf[0] = boat_capacity;
            --number_of_trips;

            if (number_of_trips == 0) {
                printf("[КАТЕР] Путешествия закончились\n");
                if (semctl(sem_id, 0, IPC_RMID) < 0) {
                    printf("Не удалось удалить семафор\n");
                    exit(-1);
                }

                return 0;
            }
        }

        apply_sem_op(sem_id, 1);
    }
}
