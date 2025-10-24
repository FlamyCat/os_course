cmake_minimum_required(VERSION 3.31)
project(os_course C)

set(CMAKE_C_STANDARD 23)

add_executable(server server.c message.h)
add_executable(client client.c message.h)
add_executable(killer killer.c message.h)
