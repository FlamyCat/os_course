#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <limits.h>

void set_nonblocking(const int fd) {
    const int flags = fcntl(fd, F_GETFL);
    if (flags == -1) {
        perror("Failed to get flags");
        return;
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("Failed to set flags");
    }
}

int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        perror("Cannot create pipe");
        return 1;
    }

    set_nonblocking(fd[1]);

    constexpr char data[] = "1";

    for (unsigned long long i = 0; true; ++i) {
        if (i == ULLONG_MAX) {
            printf("Overflow\n");
            break;
        }

        const ssize_t bytes = write(fd[1], data, sizeof(data));

        if (bytes == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                printf("Pipe full. Size (bytes): %llu\n", i);
            } else {
                perror("Failed to write to pipe");
            }

            break;
        }
    }

    close(fd[0]);
    close(fd[1]);
    return 0;
}
