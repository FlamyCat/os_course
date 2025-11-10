// ReSharper disable CppDFALoopConditionNotUpdated
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int current_number_of_passengers = 0;
int boat_capacity;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void read_boat_capacity() {
    printf("Введите вместимость катера: ");
    if (scanf("%d", &boat_capacity) != 1) { // NOLINT(*-err34-c)
        printf("Не удалось прочитать вместимость катера\n");
        exit(1);
    }
}

void read_number_of_trips(int* number_of_trips) {
    printf("Введите количество путешествий: ");
    if (scanf("%d", number_of_trips) != 1) { // NOLINT(*-err34-c)
        printf("Не удалось прочитать количество путешествий\n");
        exit(1);
    }
}

void* passenger(void* args) {
    const int passenger_id = *(int*)args;

    pthread_mutex_lock(&mutex);

    while (current_number_of_passengers == boat_capacity) {
        printf("[ПАССАЖИР %d] Жду возможности взойти на катер\n", passenger_id);

        pthread_cond_wait(&cond, &mutex);
        pthread_cond_signal(&cond);
    }

    ++current_number_of_passengers;
    printf("[ПАССАЖИР %d] Поднялся на борт!\n", passenger_id);

    pthread_cond_signal(&cond);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(void) {
    int number_of_trips;
    read_boat_capacity();
    read_number_of_trips(&number_of_trips);

    const int total_number_of_passengers = number_of_trips * boat_capacity;

    pthread_t passenger_threads[total_number_of_passengers];
    int thread_ids[total_number_of_passengers];
    for (int i = 0; i < total_number_of_passengers; ++i) {
        thread_ids[i] = i;
        pthread_create(&passenger_threads[i], NULL, passenger, &thread_ids[i]);
    }

    while (number_of_trips > 0) {
        pthread_mutex_lock(&mutex);

        while (current_number_of_passengers < boat_capacity) {
            pthread_cond_wait(&cond, &mutex);
        }

        printf("[КАТЕР] Все места заняты, начинаем путешествие!\n");

        current_number_of_passengers = 0;

        for (int i = 0; i < boat_capacity; ++i) {
            pthread_cond_signal(&cond);
        }

        pthread_mutex_unlock(&mutex);

        --number_of_trips;
    }

    for (int i = 0; i < total_number_of_passengers; ++i) {
        if (pthread_join(passenger_threads[i], NULL)) {
            printf("Не удалось дождаться пассажира %d", i);
        }
    }

    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&mutex);

    return 0;
}
