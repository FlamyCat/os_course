// Исходный код программы, пишущей в pipe

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(const int argc, char* argv[]) {
    if (argc < 2) {
        printf("Недостаточно аргументов\n");
        exit(1);
    }

    const int fd = atoi(argv[1]);
    const char* message = "Msg";

    const ssize_t size = write(fd, message, 4);

    if (size != 14) {
        printf("[WRITER] Can't fully write the string to pipe\n");
        exit(-1);
    }

    if (close(fd) < 0) {
        printf("[WRITER] Can't close writing side of pipe\n");
        exit(-1);
    }
}
