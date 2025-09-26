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
    constexpr char string[] = "Hello, world!";
    //
    // Clear the file creation mask of the current process so that
    // the access rights of the created file exactly match the open () call parameter.
    //
    (void)umask(0);
    //
    // Try to open a file named myfile in the current directory for output operations only.
    // If the file does not exist, try to create it with access rights 0666,
    // i.e. read-write for all categories of users.
    //
    if ((fd = open("myfile", O_WRONLY | O_CREAT, 0666)) < 0) {
        printf("Can\'t open file\n");
        exit(-1);
    }
    //
    // Try to write 14 bytes from our array to the file,
    // i.e. the entire string "Hello, world!" along with the end-of-line sign.
    //
    const size_t size = write(fd, string, 14);

    if (size != 14) {
        printf("Can\'t write all string\n");
        exit(-1);
    }

    if (close(fd) < 0) {
        printf("Can\'t close file\n");
    }

    return 0;
}
