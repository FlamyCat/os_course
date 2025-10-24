// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include "message.h"

int main(void) {
    const pid_t client_id = getpid();

    printf("Введите вещественное число: ");
    double num;
    if (scanf("%lf", &num) < 1) {
        printf("Некорректный ввод\n");
        exit(-1);
    }

    const char pathname[] = "../server.c";
    key_t key;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Не удалось получить ключ\n");
        exit(-1);
    }

    int msg_queue_id;
    if ((msg_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        printf("Не удалось получить ID очереди сообщений\n");
        exit(-1);
    }

    struct message msg;
    msg.message_type = CLIENT_REQUEST;
    msg.body.num = num;
    msg.body.pid = client_id;

    const size_t len = sizeof(msg.body);
    if (msgsnd(msg_queue_id, &msg, len, 0) < 0) {
        printf("Не удалось отправить сообщение на сервер\n");
        msgctl(msg_queue_id, IPC_RMID, nullptr);
        exit(-1);
    }

    struct message reply;
    if (msgrcv(msg_queue_id, &reply, len, client_id, 0) < 0) {
        printf("Не удалось прочитать ответ сервера\n");
        exit(-1);
    }

    printf("Ответ: %lf", reply.body.num);
}
