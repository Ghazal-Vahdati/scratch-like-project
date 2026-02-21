cmake_minimum_required(VERSION 3.25)
project(scratch_take3)

set(CMAKE_CXX_STANDARD 17)

include_directories(C:/MinGW/MinGW/include)
link_directories(C:/MinGW/MinGW/lib)

add_executable(scratch_take3
        scratch.cpp
        ui.cpp
        SDL.h
        structures.h
        blocks_common.h
        blocks_common.cpp
        motion_blocks.cpp
        looks_blocks.cpp
        sound_blocks.cpp
        events_blocks.cpp
        control_blocks.cpp
        sensing_blocks.cpp
        operators_blocks.cpp
        variables_blocks.cpp
        engine.h
        engine.cpp
)

target_link_libraries(scratch_take3
        mingw32
        SDL2main
        SDL2
        SDL2_ttf
        SDL2_image
)