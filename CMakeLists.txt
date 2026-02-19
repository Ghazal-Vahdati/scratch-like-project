cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/main_loop.h
        src/main_loop.cpp
        include/structures.h
        include/engine.h
        src/engine.cpp
        src/motion_blocks.cpp
        src/operators_blocks.cpp
        src/variables.cpp
        src/event_blocks.cpp
        src/control_blocks.cpp
        src/looks_blocks.cpp
)
target_include_directories(scratch-like-project PRIVATE "${CMAKE_SOURCE_DIR}/include")

target_link_libraries(${PROJECT_NAME} -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer)