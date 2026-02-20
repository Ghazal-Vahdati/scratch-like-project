cmake_minimum_required(VERSION 3.20)
project(scratch-like-project)

set(CMAKE_CXX_STANDARD 17)

add_executable(scratch-like-project
        src/main.cpp
        include/model/ProjectState.h
        include/file/SaveProject.h
        src/file/SaveProject.cpp
        include/file/LoadProject.h
        src/file/LoadProject.cpp
        include/file/NewProject.h
        include/file/PromptSave.h
        src/file/NewProject.cpp
        src/file/PromptSave.cpp
        include/file/DeleteProject.h
        src/file/DeleteProject.cpp
        include/file/SerializeProject.h
        src/file/SerializeProject.cpp
        include/file/FileMenu.h
        src/file/FileMenu.cpp
)


target_include_directories(scratch-like-project PRIVATE include)