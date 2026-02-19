cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/model/SpriteState.h
        src/model/SpriteState.cpp
        include/sensing/Input.h
        src/sensing/Input.cpp
        include/sensing/Timer.h
        src/sensing/Timer.cpp
        include/sensing/Distance.h
        src/sensing/Distance.cpp
        include/sensing/Touching.h
        src/sensing/Touching.cpp
        include/sensing/Drag.h
        src/sensing/Drag.cpp
        include/sensing/AskAnswer.h
        src/sensing/AskAnswer.cpp

)
target_include_directories(scratch-like-project PRIVATE "include")

target_link_libraries(${PROJECT_NAME} -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer)