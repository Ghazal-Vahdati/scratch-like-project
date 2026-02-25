cmake_minimum_required(VERSION 3.25)
project(scratch_take3)

set(CMAKE_CXX_STANDARD 17)

include_directories(C:/MinGW/MinGW/include)
include_directories(Codeblocks)
include_directories(.)
link_directories(C:/MinGW/MinGW/lib)

add_executable(scratch_take3
        scratch.cpp
        ui.cpp
        SDL.h
        structures.h
        engine.h
        engine.cpp
        blocks_common.h
        blocks_common.cpp
        Codeblocks/motion_blocks.cpp
        Codeblocks/looks_blocks.cpp
        Codeblocks/sound_blocks.cpp
        Codeblocks/events_blocks.cpp
        Codeblocks/control_blocks.cpp
        Codeblocks/sensing_blocks.cpp
        Codeblocks/operators_blocks.cpp
        Codeblocks/variables_blocks.cpp
        sound/SoundEntry.h
        sound/SoundEntry.cpp
        sound/SoundLibrary.h
        sound/SoundLibrary.cpp
        sound/SoundManager.h
        sound/SoundManager.cpp
        model/ProjectState.h
        file/FileMenu.h
        file/FileMenu.cpp
        file/NewProject.h
        file/NewProject.cpp
        file/SaveProject.h
        file/SaveProject.cpp
        file/LoadProject.h
        file/LoadProject.cpp
        file/DeleteProject.h
        file/DeleteProject.cpp
        file/PromptSave.h
        file/PromptSave.cpp
        file/SerializeProject.h
        file/SerializeProject.cpp
        model/ProjectState.h
        Setting_Panel.h
        Setting_Panel.cpp
        VariablesPanel.h
        VariablesPanel.cpp
)

target_link_libraries(scratch_take3
        mingw32
        SDL2main
        SDL2
        SDL2_ttf
        SDL2_image
)