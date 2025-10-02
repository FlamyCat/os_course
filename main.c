#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void run_child(const int fd) {
    char fd_as_str[20];
    sprintf(fd_as_str, "%d", fd);

    execl("pipe_writer", "pipe_writer", fd_as_str, (char*)NULL);

    printf("[MAIN] Failed to start the child/writer\n");
    exit(2);
}

void run_parent(const int fd) {
    char fd_as_str[20];
    sprintf(fd_as_str, "%d", fd);

    execl("pipe_reader", "pipe_reader", fd_as_str, (char*)NULL);
    printf("[MAIN] Failed to start the parent/reader\n");
    exit(2);
}

int main() {
    int fd[2];

    if (pipe(fd) < 0) {
        printf("[MAIN] Can't open pipe\n");
        exit(-1);
    }

    const int result = fork();

    if (result < 0) {
        printf("[MAIN] Can't fork child\n");
        exit(-1);
    }

    if (result == 0) {
        run_child(fd[1]);
    } else {
        run_parent(fd[0]);
    }

    return 0;
}
