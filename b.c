#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include "message_buf.h"
#include "message_types.h"

#define LAST_MESSAGE 1

int main(void) {
    int msg_queue_id;
    char pathname[] = "../a.c";
    key_t key;

    struct message_buf received_message_buffer;
    struct message_buf sent_message_buffer;

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }

    if ((msg_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        printf("Can\'t get msqid\n");
        exit(-1);
    }

    while (1) {
        int maxlen = sizeof(received_message_buffer.body);
        size_t len = maxlen;

        if ((len = msgrcv(msg_queue_id, (struct msgbuf *)&received_message_buffer, maxlen, 0, 0)) < 0) {
            printf("Can\'t receive message from queue\n");
            exit(-1);
        }
        //
        // If the received message is of type LAST_MESSAGE,
        // then terminate and remove the message queue from the system.
        // Otherwise, print the text of the received message.
        //
        if (received_message_buffer.message_type == LAST_MESSAGE) {
            exit(0);
        }

        printf("message type = %ld, info = \"%s\" (received from process %d)\n", received_message_buffer.message_type, received_message_buffer.body.msg, received_message_buffer.body.pid);

        sent_message_buffer.message_type = MESSAGE_FROM_B;
        strcpy(sent_message_buffer.body.msg, "Hello, A!");
        sent_message_buffer.body.pid = getpid();

        // Send response
        len = sizeof(sent_message_buffer.body);
        if (msgsnd(msg_queue_id, (struct msgbuf*)&sent_message_buffer, len, 0) < 0) {
            printf("Can\'t send message to queue\n");
            exit(-1);
        }
    }
}
