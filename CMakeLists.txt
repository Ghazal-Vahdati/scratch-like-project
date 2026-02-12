cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/main_loop.h
        src/main_loop.cpp)
