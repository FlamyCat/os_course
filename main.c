#include <sys/types.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void read_file(const int fd, const int size) {
    char* buf = calloc(0, size);

    const ssize_t ret_code = read(fd, buf, size);

    if (ret_code < 0) {
        printf("Ошибка при чтении файла\n");
    } else if (ret_code == 0) {
        printf("Достигнут конец файла");
    }

    printf("%s\n", buf);

    free(buf);
}

int main() {
    int fd;
    if ((fd = open("myfile", O_RDONLY)) < 0) {
        printf("Не удалось открыть файл\n");
        exit(-1);
    }

    read_file(fd, 14);

    if (close(fd) < 0) {
        printf("Не удалось закрыть файл");
    }

    return 0;
}
