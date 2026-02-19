cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/sensing/timer.h
        include/sensing/drag.h
        include/sensing/input.h
        include/sensing/AskAnswer.h
        include/sensing/distance.h
        include/sensing/touching.h
)