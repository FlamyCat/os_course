#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main() {
    constexpr char name[] = "aaa.fifo";

    const int ret_code = mkfifo(name, 0666);
    if (ret_code < 0) {
        if (errno == EEXIST) {
            printf("[MAIN] FIFO already exists, continuing\n");
        } else {
            printf("[MAIN] Can't create FIFO\n");
            exit(-1);
        }
    } else {
        printf("[MAIN] FIFO created successfully\n");
    }

    int fd;

    if ((fd = open(name, O_WRONLY)) < 0) {
        printf("[MAIN] Can't open FIFO for writing\n");
        exit(-1);
    }

    const ssize_t size = write(fd, "Hello, world!", 14);

    if (size != 14) {
        printf("[MAIN] Can't write all string to FIFO\n");
        exit(-1);
    }

    if (close(fd) < 0) {
        printf("[MAIN] Can't close FIFO\n");
        exit(-1);
    }

    printf("[MAIN] Exit\n");
    return 0;
}