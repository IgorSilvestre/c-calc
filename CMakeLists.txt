cmake_minimum_required(VERSION 4.1)
project(c_calc C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(c_calc
        main.c
        stack.c
        stack.h)
