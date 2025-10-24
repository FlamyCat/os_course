// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include "message.h"

int main(void) {
    const char pathname[] = "../server.c";
    key_t key;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Не удалось сгенерировать ключ\n");
        exit(-1);
    }

    int msg_queue_id;
    if ((msg_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        printf("Не удалось получить ID очереди\n");
        exit(-1);
    }

    struct message msg;
    msg.message_type = TERMINATION_REQUEST;
    msg.body.pid = getpid();

    const size_t len = sizeof(msg.body);
    if (msgsnd(msg_queue_id, &msg, len, 0) < 0) {
        printf("Не удалось отправить сообщение на сервер\n");
        exit(-1);
    }
}
