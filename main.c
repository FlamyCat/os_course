#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAIN_THREAD 0
#define CHILD_THREAD 1

int a = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void enter_critical_section(void) {
    if (pthread_mutex_lock(&m)) {
        perror("Failed to lock mutex");
        exit(1);
    }
}

void leave_critical_section(void) {
    if (pthread_mutex_unlock(&m)) {
        perror("Failed to unlock mutex");
        exit(1);
    }
}

void* add_one(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        enter_critical_section();
        a += 1;
        leave_critical_section();
    }
    return NULL;
}

int main(void) {
    pthread_t tid = 0;

    const int status = pthread_create(&tid, NULL, add_one, NULL); // NOLINT(*-use-nullptr)
    if (status != 0) {
        printf("ERR: can't create thread, status = %d\n", status);
        exit(-1);
    }

    for (int i = 0; i < 1000000; i++) {
        enter_critical_section();
        ++a;
        leave_critical_section();
    }

    if (pthread_join(tid, NULL) != 0) { // NOLINT(*-use-nullptr)
        perror("ERR: joining thread");
        return 1;
    }

    printf("%d\n", a);

    if (pthread_mutex_destroy(&m)) {
        perror("Failed to destroy mutex");
        exit(1);
    }

    return 0;
}
