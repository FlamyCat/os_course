// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>

#include "message_buffer.h"

int main() {
    const char path[] = "../boat.c";

    key_t key;
    if ((key = ftok(path, 0)) < 0) {
        perror("Не удалось получить ключ");
        exit(-1);
    }

    int message_queue_id;
    if ((message_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        perror("Не удалось получить очередь сообщений");
        exit(-1);
    }

    struct message_buffer message_buffer;

    const pid_t passenger_id = getpid();
    message_buffer.message_type = 1;
    message_buffer.body.passenger_id = passenger_id;

    printf("[ПАССАЖИР %d] Прибыл на пристань, жду возможности подняться на борт\n", passenger_id);

    const size_t len = sizeof(message_buffer.body);
    if (msgsnd(message_queue_id, (struct msgbuf*)&message_buffer, len, 0) < 0) {
        perror("Не удалось отправить сообщение в очередь");
        msgctl(message_queue_id, IPC_RMID, nullptr);
        exit(-1);
    }

    const int max_msg_len = sizeof(message_buffer.body);
    if (msgrcv(message_queue_id, (struct msgbuf*)&message_buffer, max_msg_len, passenger_id, 0) < 0) {
        perror("Не удалось получить сообщение из очереди\n");
        exit(-1);
    }

    printf("[ПАССАЖИР %d] Поднялся на борт\n", passenger_id);
}
