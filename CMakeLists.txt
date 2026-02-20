cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/sound/SoundEntry.h
        include/sound/SoundLibrary.h
        include/sound/SoundManager.h
        src/sound/SoundEntry.cpp
        src/sound/SoundLibrary.cpp
        src/sound/SoundManager.cpp
)

target_include_directories(scratch-like-project PRIVATE "include")

target_link_libraries(${PROJECT_NAME} -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer)