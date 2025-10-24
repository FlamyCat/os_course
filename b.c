#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include "message_buf.h"

#define LAST_MESSAGE 255

int main(void) {
    int message_queue_id;
    char pathname[] = "../a.c";
    key_t key;

    struct message_buf message_buffer;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }

    if ((message_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        printf("Can\'t get msqid\n");
        exit(-1);
    }

    while (1) {
        size_t len;
        //
        // In an infinite loop, accept messages of any type in FIFO order
        // with a maximum length of 81 characters
        // until a message of type LAST_MESSAGE is received.
        //
        int maxlen = sizeof(message_buffer);

        if ((len = msgrcv(message_queue_id, (struct msgbuf *)&message_buffer, maxlen, 0, 0)) < 0) {
            printf("Can\'t receive message from queue\n");
            exit(-1);
        }
        //
        // If the received message is of type LAST_MESSAGE,
        // then terminate and remove the message queue from the system.
        // Otherwise, print the text of the received message.
        //
        if (message_buffer.message_type == LAST_MESSAGE) {
            msgctl(message_queue_id, IPC_RMID, nullptr);
            exit(0);
        }

        printf("message type = %ld, info = \"%s\" (received from procces %d)\n", message_buffer.message_type, message_buffer.body.msg, message_buffer.body.pid);
    }
}
