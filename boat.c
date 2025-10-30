// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include "message_buffer.h"
#include "io.h"

void log_msg(const char* message) {
    printf("[КАТЕР] %s\n", message);
}

int main(void) {
    int boat_capacity, number_of_trips;
    read_boat_capacity(&boat_capacity);
    read_number_of_trips(&number_of_trips);

    const char path[] = "../boat.c";

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        perror("Не удалось получить ключ\n");
        exit(-1);
    }

    int message_queue_id;
    if ((message_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        perror("Не удалось получить очередь сообщений\n");
        exit(-1);
    }

    struct message_buffer message_buffer;

    log_msg("Катер прибыл на пристань и ожидает пассажиров");

    while (number_of_trips > 0) {
        int current_boat_capacity = boat_capacity;

        while (current_boat_capacity > 0) {
            const int max_msg_len = sizeof(message_buffer.body);
            if (msgrcv(message_queue_id, (struct msgbuf*)&message_buffer, max_msg_len, 0, 0) < 0) {
                perror("Не удалось получить сообщение из очереди");
                exit(-1);
            }

            const pid_t passenger_id = message_buffer.body.passenger_id;
            printf("[КАТЕР] Пассажир %d принят на борт\n", passenger_id);

            const size_t len = sizeof(message_buffer.body);
            message_buffer.message_type = passenger_id;
            if (msgsnd(message_queue_id, (struct msgbuf*)&message_buffer, len, 0) < 0) {
                printf("Не удалось отправить сообщение в очередь\n");
                msgctl(message_queue_id, IPC_RMID, nullptr);
                exit(-1);
            }

            --current_boat_capacity;
        }

        log_msg("Все места заняты, катер отправляется в путешествие");
        --number_of_trips;
    }

    log_msg("Все путешествия завершены");

    if (msgctl(message_queue_id, IPC_RMID, nullptr) < 0) {
        perror("Не удалось удалить очередь");
    }

    return 0;
}
