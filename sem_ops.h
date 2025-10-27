#ifndef OS_COURSE_SEM_OPS_H
#define OS_COURSE_SEM_OPS_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/sem.h>

inline void apply_sem_op(const int sem_id, const short op) {
    struct sembuf sem_buf;
    sem_buf.sem_num = 0;
    sem_buf.sem_op = op;
    sem_buf.sem_flg = 0;

    if (semop(sem_id, &sem_buf, 1) < 0) {
        perror("Ошибка semop\n");
        exit(-1);
    }
}

#endif //OS_COURSE_SEM_OPS_H