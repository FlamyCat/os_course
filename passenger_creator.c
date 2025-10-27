// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include "io.h"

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
            execl(program, program, (char*)nullptr);

            perror("Не удалось запустить очередной процесс\n");
            exit(-1);
        }
    }

    pid_t pid;
    while ((pid = wait(nullptr)) > 0) {
        printf("Пассажир %d отправился в путешествие\n", pid);
    }

    if (errno != ECHILD) {
        perror("Ошибка при ожидании пассажира\n");
    }
}
