cmake_minimum_required(VERSION 3.31)
project(os_course C)

set(CMAKE_C_STANDARD 23)

add_executable(os_course a.c
        message_buf.h
        message_types.h)
add_executable(os_course_b b.c
        message_buf.h
        message_types.h)
