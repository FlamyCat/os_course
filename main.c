#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    int result;

    constexpr char name[] = "aaa.fifo";

    if (mkfifo(name, 0666) < 0) {
        printf("Can't create FIFO\n");
        exit(-1);
    }

    if ((result = fork()) < 0) {
        printf("Can't fork child\n");
        exit(-1);
    }
    if (result > 0) {
        int fd;
        /* Parent process */

        if ((fd = open(name, O_WRONLY)) < 0) {
            printf("Can't open FIFO for writing\n");
            exit(-1);
        }

        const size_t size = write(fd, "Hello, world!", 14);

        if (size != 14) {
            printf("Can't write all string to FIFO\n");
            exit(-1);
        }

        if (close(fd) < 0) {
            printf("parent: Can't close FIFO\n");
            exit(-1);
        }

        printf("Parent exit\n");
    }
    return 0;
}
