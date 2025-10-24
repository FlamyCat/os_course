// ReSharper disable CppVariableCanBeMadeConstexpr
#include <stdio.h>
#include <stdlib.h>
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
    struct message reply;

    while (1) {
        const size_t max_len = sizeof(msg.body.num);
        if (msgrcv(msg_queue_id, &msg, max_len, -TERMINATION_REQUEST, 0) < 0) {
            printf("Не удалось прочитать сообщение\n");
            exit(-1);
        }

        if (msg.message_type == TERMINATION_REQUEST) {
            printf("Получен запрос на завершение работы\n");
            // Очередь сообщений намеренно не очищается, чтобы при следующей сессии прочитать оставшиеся сообщения
            // от клиентов

            reply.message_type = msg.body.pid;
            if (msgsnd(msg_queue_id, &reply, max_len, 0) < 0) {
                printf("Не удалось отправить ответ о завершении работы\n");
                msgctl(msg_queue_id, IPC_RMID, nullptr);
                exit(-1);
            }

            return 0;
        }

        reply.message_type = msg.body.pid;
        reply.body.num = msg.body.num * msg.body.num;
        if (msgsnd(msg_queue_id, &reply, max_len, 0) < 0) {
            printf("Не удалось отправить ответ клиенту\n");
            msgctl(msg_queue_id, IPC_RMID, nullptr);
            exit(-1);
        }
    }
}
