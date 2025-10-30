// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>

int main() {
    const char path[] = "../boat.c";

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        printf("Не удалось получить ключ\n");
        exit(-1);
    }
}
