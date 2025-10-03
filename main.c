// ReSharper disable CppUseAuto
// ReSharper disable CppVariableCanBeMadeConstexpr
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    struct stat st;
    size_t file_size;
    const char path[] = "../main.c";
    if (stat(path, &st) == 0) {
        file_size = st.st_size;
    } else {
        printf("Failed to get file size\n");
        exit(-1);
    }

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        printf("Can't generate key\n");
        exit(-1);
    }

    int shmid;
    size_t shmem_size = (file_size + 1) * sizeof(char);
    if ((shmid = shmget(key, shmem_size, 0666 | IPC_CREAT | IPC_EXCL)) < 0) {
        if (errno != EEXIST) {
            printf("Can\'t create shared memory\n");
            exit(-1);
        }

        if ((shmid = shmget(key, shmem_size, 0)) < 0) {
            printf("Can't find shared memory\n");
            exit(-1);
        }
    }

    char* buf;
    if ((buf = (char*)shmat(shmid, NULL, 0)) == (char*)-1) { // NOLINT(*-use-nullptr)
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    buf[0] = 0;

    const int fd = open(path, O_RDONLY);

    if (fd == -1) {
        printf("Can't open file\n");
        exit(-1);
    }

    if (read(fd, buf + 1, file_size) == -1) {
        printf("Can't read file\n");
        exit(-1);
    }

    if (close(fd) == -1) {
        printf("Can't close file\n");
        exit(-1);
    }

    buf[0] = 1;

    return 0;
}
