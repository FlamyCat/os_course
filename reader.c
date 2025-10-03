// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/stat.h>

int main(void) {
    const char path[] = "../main.c";

    size_t file_size;
    struct stat st;
    if (stat(path, &st) == 0) {
        file_size = st.st_size;
    } else {
        printf("Failed to get file size\n");
        exit(-1);
    }

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }

    int shmid;
    const size_t shmem_size = (file_size + 1) * sizeof(char);
    if ((shmid = shmget(key, shmem_size, 0)) < 0) {
        printf("Can't find shared memory\n");
        exit(-1);
    }

    char *buf;
    if ((buf = (char*)shmat(shmid, NULL, 0)) == (char*)-1) { // NOLINT(*-use-nullptr)
        printf("Can't attach shared memory\n");
        exit(-1);
    }

    if (buf[0] != 1) {
        printf("The writer is not ready yet\n");
        exit(1);
    }

    printf("%s\n", buf + 1);

    if (shmdt(buf) < 0) {
        printf("Can't detach shared memory\n");
        exit(-1);
    }

    if (shmctl(shmid, IPC_RMID, NULL) == -1) { // NOLINT(*-use-nullptr)
        printf("Failed to remove shared memory resource\n");
        exit(-1);
    }
}
