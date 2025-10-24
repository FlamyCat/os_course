// ReSharper disable CppVariableCanBeMadeConstexpr
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <unistd.h>
#include "message_buf.h"
#include "message_types.h"

int main(void) {
    int msg_queue_id; // IPC descriptor for the message queue
    const char pathname[] =
        "../a.c"; // The file name used to generate the key.
    // A file with this name must exist in the current directory.
    key_t key; // IPC key
    size_t len; // Cycle counter and the length of the informative part of the
    // message

    if ((key = ftok(pathname, 0)) < 0) {
        printf("Can\'t generate key\n");
        exit(-1);
    }
    //
    // Trying to get access by key to the message queue, if it exists,
    // or create it, with read & write access for all users.
    //
    if ((msg_queue_id = msgget(key, 0666 | IPC_CREAT)) < 0) {
        printf("Can\'t get msqid\n");
        exit(-1);
    }

    /* Send information */

    struct message_buf sent_message_buffer;
    struct message_buf received_message_buffer;

    for (int i = 1; i <= 5; i++) {
        //
        // Fill in the structure for the message and
        // determine the length of the informative part.
        //
        sent_message_buffer.message_type = MESSAGE_FROM_A;
        strcpy(sent_message_buffer.body.msg, "Hello, B!");
        sent_message_buffer.body.pid = getpid();
        len = sizeof(sent_message_buffer.body);
        //
        // Send the message. If there is an error,
        // report it and delete the message queue from the system.
        //
        if (msgsnd(msg_queue_id, (struct msgbuf*)&sent_message_buffer, len, 0) < 0) {
            printf("Can\'t send message to queue\n");
            msgctl(msg_queue_id, IPC_RMID, nullptr);
            exit(-1);
        }
    }

    // Tell b we're done
    sent_message_buffer.message_type = LAST_MESSAGE;
    len = 0;

    if (msgsnd(msg_queue_id, (struct msgbuf*)&sent_message_buffer, len, 0) < 0) {
        printf("Can\'t send message to queue\n");
        msgctl(msg_queue_id, IPC_RMID, nullptr);
        exit(-1);
    }

    // Get messages from b
    for (int i = 0; i < 5; i++) {
        int maxlen = sizeof(received_message_buffer);

        if ((len = msgrcv(msg_queue_id, (struct msgbuf*)&received_message_buffer, maxlen, MESSAGE_FROM_B, 0)) < 0) {
            printf("Can\'t receive message from queue\n");
            exit(-1);
        }

        printf("message type = %ld, info = \"%s\" (received from process %d)\n", received_message_buffer.message_type,
               received_message_buffer.body.msg, received_message_buffer.body.pid);
    }

    msgctl(msg_queue_id, IPC_RMID, nullptr);
    return 0;
}
