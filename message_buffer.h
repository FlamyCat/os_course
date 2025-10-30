#ifndef OS_COURSE_MESSAGE_BUFFER_H
#define OS_COURSE_MESSAGE_BUFFER_H
#include <signal.h>

struct message_buffer {
    long message_type;

    struct {
        pid_t passenger_id;
    } body;
};


#endif //OS_COURSE_MESSAGE_BUFFER_H