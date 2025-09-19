#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    const pid_t pid = fork();

    switch (pid) {
        case -1:
            printf("Ошибка при клонировании процесса\n");
            break;
        case 0:
            execle("/usr/bin/echo", "/usr/bin/echo", "Дочерний процесс - echo\n", (char*)NULL);

            perror("Ошибка при вызове execle");
            exit(1);
        default:
            printf("Родительский процесс: %d\n", getpid());
            break;
    }
}
