cmake_minimum_required(VERSION 3.31)
project(os_course C)

set(CMAKE_C_STANDARD 23)

add_executable(os_course main.c)
add_executable(pipe_reader reader.c)
add_executable(pipe_writer writer.c)
