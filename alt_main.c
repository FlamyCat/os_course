#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

int main(void) {
    char resstring[14];
    constexpr char name[] = "aaa.fifo";

    const int ret_code = mkfifo(name, 0666);
    if (ret_code < 0) {
        if (errno == EEXIST) {
            printf("[ALT MAIN] FIFO already exists, continuing\n");
        } else {
            printf("[ALT MAIN] Can't create FIFO\n");
            exit(-1);
        }
    } else {
        printf("[ALT MAIN] FIFO created successfully\n");
    }

    const int fd = open(name, O_RDONLY);

    if (fd < 0) {
        printf("[ALT MAIN] Can't open FIFO for reading\n");
        exit(-1);
    }

    const ssize_t size = read(fd, resstring, 14);

    if (size < 0) {
        printf("[ALT MAIN] Can't read string from FIFO\n");
        exit(-1);
    }

    printf("[ALT MAIN] Exit, resstring: \"%s\"\n", resstring);

    if (close(fd) < 0) {
        printf("[ALT MAIN] Can't close FIFO\n");
        exit(-1);
    }
}
