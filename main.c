// ReSharper disable CppDFALoopConditionNotUpdated
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int current_number_of_passengers = 0;
int boat_capacity;
bool passengers_can_disembark = false;

pthread_mutex_t embark_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t embark_cond = PTHREAD_COND_INITIALIZER;

pthread_mutex_t disembark_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t disembark_cond = PTHREAD_COND_INITIALIZER;

pthread_mutex_t trip_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t trip_cond = PTHREAD_COND_INITIALIZER;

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

    pthread_mutex_lock(&embark_mutex);

    while (current_number_of_passengers == boat_capacity) {
        //     printf("[ПАССАЖИР %d] Жду возможности взойти на катер\n", passenger_id);
        //
        pthread_cond_wait(&embark_cond, &embark_mutex);
    }

    pthread_mutex_unlock(&embark_mutex);

    ++current_number_of_passengers;
    printf("[ПАССАЖИР %d] Поднялся на борт!\n", passenger_id);

    pthread_mutex_lock(&trip_mutex);
    while (!passengers_can_disembark) {
        pthread_cond_wait(&trip_cond, &trip_mutex);
    }
    pthread_mutex_unlock(&trip_mutex);

    pthread_mutex_lock(&disembark_mutex);
    --current_number_of_passengers;
    pthread_cond_signal(&disembark_cond);
    pthread_mutex_unlock(&disembark_mutex);

    pthread_mutex_unlock(&embark_mutex);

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
        pthread_mutex_lock(&trip_mutex);
        passengers_can_disembark = false;
        pthread_mutex_unlock(&trip_mutex);

        while (current_number_of_passengers < boat_capacity) {
            pthread_mutex_lock(&embark_mutex);
            pthread_cond_signal(&embark_cond);
            pthread_mutex_unlock(&embark_mutex);
        }

        printf("[КАТЕР] Все места заняты, начинаем путешествие!\n");

        pthread_mutex_lock(&trip_mutex);
        passengers_can_disembark = true;
        pthread_cond_broadcast(&trip_cond);
        pthread_mutex_unlock(&trip_mutex);

        pthread_mutex_lock(&disembark_mutex);
        while (current_number_of_passengers) {
            pthread_cond_wait(&disembark_cond, &disembark_mutex);
        }
        pthread_mutex_unlock(&disembark_mutex);

        --number_of_trips;
    }

    printf("[КАТЕР] Путешествия закончились\n");

    for (int i = 0; i < total_number_of_passengers; ++i) {
        if (pthread_join(passenger_threads[i], NULL)) {
            printf("Не удалось дождаться пассажира %d", i);
        }
    }

    pthread_cond_destroy(&embark_cond);
    pthread_mutex_destroy(&embark_mutex);
    pthread_cond_destroy(&disembark_cond);
    pthread_mutex_destroy(&disembark_mutex);

    return 0;
}
