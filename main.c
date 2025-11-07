#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAIN_THREAD 0
#define CHILD_THREAD 1

int a = 0;

_Atomic int flag[2] = {0, 0};
_Atomic int turn = 0;

void enter_critical_section(const int process_id) {
    const int other = 1 - process_id;

    flag[process_id] = 1;

    turn = other;

    while (flag[other] && turn == other) {}
}

void leave_critical_section(const int process_id) {
    flag[process_id] = 0;
}

void* add_one(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        enter_critical_section(CHILD_THREAD);
        a += 1;
        leave_critical_section(CHILD_THREAD);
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
        enter_critical_section(MAIN_THREAD);
        ++a;
        leave_critical_section(MAIN_THREAD);
    }

    if (pthread_join(tid, NULL) != 0) { // NOLINT(*-use-nullptr)
        perror("ERR: joining thread");
        return 1;
    }

    printf("%d\n", a);

    return 0;
}
