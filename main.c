#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREADS 2

int a = 0;

void* add_one(void* nothing) {
    for (int i = 0; i < 1000000; i++)
        a += 1;
    return NULL;
}

int main(void) {
    pthread_t tid[THREADS] = {0};

    for (int i = 0; i < THREADS; i++) {
        const int status = pthread_create(&tid[i], NULL, add_one, NULL); // NOLINT(*-use-nullptr)
        if (status != 0) {
            printf("ERR: can't create thread, status = %d\n", status);
            exit(-1);
        }
    }

    for (int i = 0; i < THREADS; ++i) {
        if (pthread_join(tid[i], NULL) != 0) { // NOLINT(*-use-nullptr)
            perror("ERR: joining thread");
            return 1;
        }
    }

    printf("%d\n", a);

    return 0;
}
