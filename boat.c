// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include "sem_ops.h"
#include "io.h"

void log_msg(const char* message) {
    printf("[КАТЕР] %s\n", message);
}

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
}
