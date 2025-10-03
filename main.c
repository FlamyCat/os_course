#define _GNU_SOURCE
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

void set_nonblocking(const int fd) {
    const int flags = fcntl(fd, F_GETFL);
    if (flags == -1) {
        perror("Failed to get flags");
        exit(1);
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("Failed to set flags");
        exit(2);
    }
}

int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        perror("Cannot create pipe");
        exit(4);
    }

    set_nonblocking(fd[1]);

    constexpr char data[] = "1";

    for (unsigned long long i = 0; true; ++i) {
        if (i == ULLONG_MAX) {
            printf("Overflow\n");
            break;
        }

        const ssize_t bytes = write(fd[1], data, 1);

        if (bytes == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                printf("Pipe full. Size (bytes): %llu\n", i);
            } else {
                perror("Failed to write to pipe");
                exit(3);
            }

            break;
        }
    }

    printf("\nAlternative answer:\n");

    const long pipe_size = fcntl(fd[0], F_GETPIPE_SZ);
    if (pipe_size == -1) {
        printf("Failed to get pipe size\n");
        exit(-1);
    }

    printf("Pipe capacity: %ld bytes\n", pipe_size);

    close(fd[0]);
    close(fd[1]);
    return 0;
}
