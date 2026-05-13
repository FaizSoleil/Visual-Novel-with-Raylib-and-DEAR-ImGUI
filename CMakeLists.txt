cmake_minimum_required(VERSION 3.16)
project(VisualNovel)

set(CMAKE_CXX_STANDARD 17)

add_library(sqlite3 STATIC
    helper_lib/sqlite/sqlite3.c
)
target_include_directories(sqlite3 PUBLIC
    helper_lib/sqlite
)

add_executable(visual_novel
    src/db_operations.cpp    
    src/main.cpp
)

target_link_libraries(visual_novel PRIVATE sqlite3)

if(UNIX)
    target_link_libraries(visual_novel PRIVATE dl pthread)
endif()