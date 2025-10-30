cmake_minimum_required(VERSION 3.31)
project(os_course C)

set(CMAKE_C_STANDARD 23)

add_executable(boat boat.c
        sem_ops.h
        io.h
        sem_ops.c
        io.c
        message_buffer.h)
add_executable(passenger_creator passenger_creator.c
        sem_ops.h
        io.h
        sem_ops.c
        io.c)
add_executable(passenger passenger.c
        sem_ops.h
        sem_ops.c
        io.c
        message_buffer.h)
