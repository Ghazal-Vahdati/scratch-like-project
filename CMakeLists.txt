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
        include/model/SpriteState.h
        src/sensing/timer.cpp
        src/sensing/input.cpp
        src/sensing/touching.cpp
        src/sensing/AskAnswer.cpp
        src/sensing/drag.cpp
        src/sensing/distance.cpp
        src/model/SpriteState.cpp
)
target_include_directories(scratch-like-project PRIVATE "include")

target_link_libraries(${PROJECT_NAME} -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer)