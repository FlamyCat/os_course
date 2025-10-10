#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int a = 0;

void* my_thread([[maybe_unused]] void* dummy) {
    const pthread_t my_thread_id = pthread_self();

    ++a;
    printf("Thread %lu, Calculation result = %d\n", my_thread_id, a);
    return NULL;
}

int main() {
    constexpr int number_of_threads = 2;
    pthread_t thread_ids[number_of_threads];

    for (auto i = 0; i < number_of_threads; ++i) {
        const int result = pthread_create(&thread_ids[i], nullptr, my_thread, nullptr);

        if (result != 0) {
            printf("Error on thread %d create, return value = %d\n", i, result);
            exit(-1);
        }
    }

    const pthread_t my_thread_id = pthread_self();

    ++a;

    printf("Thread %lu, Calculation result = %d\n", my_thread_id, a);

    for (auto i = 0; i < number_of_threads; ++i) {
        pthread_join(thread_ids[i], nullptr);
    }

    return 0;
}
