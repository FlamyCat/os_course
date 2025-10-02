// Исходный код программы, которая будет читать из pipe.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(const int argc, char* argv[]) {
    if (argc < 2) {
        printf("[READER] There should be at least 2 args. "
            "The second one must be the file descriptor.\n");
        exit(1);
    }

    const int fd = atoi(argv[1]);
    char res_string[4];

    const ssize_t size = read(fd, res_string, 4);

    if (size < 0) {
        printf("Can't read string from pipe\n");
        exit(-1);
    }

    printf("[READER] Read: \"%s\"\n", res_string);
    printf("[READER] Exit\n");

    if (close(fd) < 0) {
        printf("[READER] Can't close the reading side of pipe\n");
        exit(-1);
    }
}
