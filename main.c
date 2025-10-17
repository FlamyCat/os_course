// ReSharper disable CppUseAutoForNumeric
// ReSharper disable CppVariableCanBeMadeConstexpr
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>

#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>

void apply_sem_op(const int sem_id, const short op) {
    struct sembuf sem_buf;
    sem_buf.sem_num = 0;
    sem_buf.sem_op = op;
    sem_buf.sem_flg = 0;

    if (semop(sem_id, &sem_buf, 1) < 0) {
        perror("semop failure");
        exit(-1);
    }
}

int main() {
    char buffer[50];

    int fd[2];
    int sem_id;
    const char path[] = "../main.c";

    int number_of_cycles;
    printf("Enter number of message exchange cycles: ");
    if (scanf("%d", &number_of_cycles) < 1) {
        printf("Failed to read number_of_cycles\n");
        exit(-1);
    }

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        printf("Can't generate key\n");
        exit(-1);
    }

    if ((sem_id = semget(key, 1, 0666 | IPC_CREAT)) < 0) {
        printf("Can't create semaphore set\n");
        exit(-1);
    }

    if (semctl(sem_id, 0, SETVAL, 0) < 0) {
        perror("semctl failure");
        exit(-1);
    }

    ssize_t size;

    if (pipe(fd) < 0) {
        printf("Can't open pipe\n");
        exit(-1);
    }

    const int result = fork();

    if (result < 0) {
        printf("Can't fork child\n");
        exit(-1);
    }

    const int parent_to_child_string_length = 14;
    const int child_to_parent_string_length = 15;
    if (result > 0) {
        /* Parent process */

        for (int i = 0; i < number_of_cycles; ++i) {
            size = write(fd[1], "Hello, child!", parent_to_child_string_length);

            if (size != parent_to_child_string_length) {
                printf("Can't write all string to pipe\n");
                exit(-1);
            }

            apply_sem_op(sem_id, 2);
            apply_sem_op(sem_id, 0);

            size = read(fd[0], buffer, child_to_parent_string_length);
            if (size != child_to_parent_string_length) {
                printf("Can't read string from pipe\n");
                exit(-1);
            }

            printf("parent: Received: %s (iteration %d)\n", buffer, i);
        }

        if (close(fd[0]) < 0) {
            printf("parent: Can't close reading side of pipe\n");
            exit(-1);
        }

        if (close(fd[1]) < 0) {
            printf("parent: Can't close writing side of pipe\n");
            exit(-1);
        }
    } else {
        /* Child process */

        for (int i = 0; i < number_of_cycles; ++i) {
            // Чтобы не допустить interleaving между read, write вычитаем 1, а не 2
            apply_sem_op(sem_id, -1);

            size = read(fd[0], buffer, parent_to_child_string_length);
            if (size != parent_to_child_string_length) {
                printf("Can't read string from pipe\n");
                exit(-1);
            }
            printf("child: Received: %s (iteration %d)\n", buffer, i);

            size = write(fd[1], "Hello, parent!", child_to_parent_string_length);
            if (size != child_to_parent_string_length) {
                printf("Can't write all string to pipe\n");
                exit(-1);
            }

            apply_sem_op(sem_id, -1);
        }

        if (close(fd[0]) < 0) {
            printf("child: Can't close reading side of pipe\n");
            exit(-1);
        }

        if (close(fd[1]) < 0) {
            printf("child: Can't close writing side of pipe\n");
            exit(-1);
        }
    }

    return 0;
}
