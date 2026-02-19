cmake_minimum_required(VERSION 3.25)
project(scratch_take3)

set(CMAKE_CXX_STANDARD 17)

include_directories(C:/MinGW/MinGW/include)
link_directories(C:/MinGW/MinGW/lib)

add_executable(scratch_take3
        scratch.cpp
        ui.cpp
        SDL.h
)

target_link_libraries(scratch_take3
        mingw32
        SDL2main
        SDL2
)
