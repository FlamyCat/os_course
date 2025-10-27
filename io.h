#ifndef OS_COURSE_IO_H
#define OS_COURSE_IO_H

#include <stdio.h>
#include <stdlib.h>

inline void read_boat_capacity(int* boat_capacity) {
    printf("Введите количество мест в катере: ");
    if (scanf("%d", boat_capacity) < 1) {
        printf("Не удалось прочитать количество мест в катере\n");
        exit(-1);
    }
}

inline void read_number_of_trips(int* number_of_trips) {
    printf("Введите количество путешествий: ");
    if (scanf("%d", number_of_trips) < 1) {
        printf("Не удалось прочитать количество поездок\n");
        exit(-1);
    }
}

#endif //OS_COURSE_IO_H