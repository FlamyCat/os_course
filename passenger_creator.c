// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "io.h"
#include "sem_ops.h"

int main() {
    int boat_capacity;
    read_boat_capacity(&boat_capacity);

    int number_of_trips;
    read_number_of_trips(&number_of_trips);

    const char program[] = "passenger";

    for (auto i = 0; i < boat_capacity * number_of_trips; ++i) {
        const pid_t pid = fork();

        if (pid == -1) {
            printf("Не удалось создать очередной процесс\n");
            exit(-1);
        }

        if (pid == 0) {
            execle(program, program, (char*)nullptr);

            printf("Не удалось запустить очередной процесс\n");
            exit(-1);
        }
    }
}
