#ifndef OS_COURSE_MESSAGE_H
#define OS_COURSE_MESSAGE_H

struct message {
    long message_type;
    double num;
};

#define SERVER_REPLY 1
#define CLIENT_REQUEST 2

#endif //OS_COURSE_MESSAGE_H