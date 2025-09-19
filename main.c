#include <stdio.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    pid_t pid = fork();

    switch (pid) {
        case -1:
            printf("Ошибка при клонировании процесса\n");
            break;
        case 0:
            execle("/usr/bin/echo", "/usr/bin/echo", "Дочерний процесс - echo\n", (char*)NULL);
            break;
        default:
            printf("Родительский процесс: %d\n", getpid());
            break;
    }
}
