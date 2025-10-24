#ifndef OS_COURSE_MESSAGE_H
#define OS_COURSE_MESSAGE_H

struct message {
    long message_type;
    struct {
        double num;
        pid_t pid;
    } body;
};

#define CLIENT_REQUEST 1
#define TERMINATION_REQUEST 2

#endif //OS_COURSE_MESSAGE_H