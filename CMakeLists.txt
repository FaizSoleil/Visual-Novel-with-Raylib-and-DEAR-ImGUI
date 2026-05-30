cmake_minimum_required(VERSION 3.16)
project(VisualNovel)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent) # adds external library upon building

# Grab Raylib into  build
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5          # grab stable release
    GIT_SHALLOW    TRUE         # faster cloning
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # Skip building raylib's examples
FetchContent_MakeAvailable(raylib)

# Dear ImGUI
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG docking 
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(
    rlimgui
    GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(rlimgui)

# build imgui as a static library
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})

# build rlimgui
add_library(rlimgui STATIC
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(rlimgui PUBLIC ${rlimgui_SOURCE_DIR})
target_link_libraries(rlimgui PUBLIC imgui raylib) # links rlimgui with imgui and raylub

add_library(sqlite3 STATIC
    helper_lib/sqlite/sqlite3.c
)
target_include_directories(sqlite3 PUBLIC
    helper_lib/sqlite
)

add_executable(visual_novel # WIN32 # to not have console windows show up when running the .exe, add 'WIN32' next to 'visual_novel'. we still need it for now so it'll stay there 
    src/db_operations.cpp
    src/renderer.cpp
    src/main.cpp
    src/TreeNode.cpp
    src/DoublyNode.cpp
    src/Tree.cpp

    #data-structure
    # src/Queue.cpp
    # src/Stack.cpp
)

target_link_libraries(visual_novel PRIVATE sqlite3 raylib rlimgui)

if(UNIX)
    target_link_libraries(visual_novel PRIVATE dl pthread)
endif()

if(WIN32)
    add_custom_command(TARGET visual_novel POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:raylib>
            $<TARGET_FILE_DIR:visual_novel>
    )
endif()