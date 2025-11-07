#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

#define THREADS 2

int a = 0;

void* add_one(void* nothing) {
    for (int i = 0; i < 1000000; i++)
        a += 1;
    return 0;
}

int main(const int argc, const char* argv[]) {
    pthread_t thread;
    int status;
    int status_addr;
    pthread_t tid[THREADS] = {0};

    for (int i = 0; i < THREADS; i++) {
        status = pthread_create(&tid[i], NULL, add_one, NULL);
        if (status != 0) {
            printf("ERR: can't create thread, status = %d\n", status);
            exit(-1);
        }
    }

    for (int i = 0; i < THREADS; ++i) {
        if (pthread_join(tid[i], NULL) < 0) {
            perror("ERR: joining thread");
            return 1;
        }
    }

    printf("%d\n", a);

    return 0;
}
