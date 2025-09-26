#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    char resstring[14];
    constexpr char name[] = "aaa.fifo";

    int fd;
    if ((fd = open(name, O_RDONLY)) < 0) {
        printf("Can't open FIFO for reading\n");
        exit(-1);
    }

    const ssize_t size = read(fd, resstring, 14);

    if (size < 0) {
        printf("Can't read string from FIFO\n");
        exit(-1);
    }

    printf("Alt exit, resstring: \"%s\"\n", resstring);

    if (close(fd) < 0) {
        printf("child: Can't close FIFO\n");
        exit(-1);
    }
}
