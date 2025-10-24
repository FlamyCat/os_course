#ifndef OS_COURSE_MESSAGE_BUF_H
#define OS_COURSE_MESSAGE_BUF_H
#include <signal.h>

struct message_buf {
    long message_type;

    struct {
        pid_t pid;
        char msg[10];
    } body;
};

#endif //OS_COURSE_MESSAGE_BUF_H
