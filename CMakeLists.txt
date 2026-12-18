cmake_minimum_required(VERSION 3.16)
project(LAB3 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(core STATIC
    source/publication.c
    source/list_container.c
    source/vlist_container.c
    source/comparator.c
    source/bubble_sort.c
    source/circle_sort.c
    source/cli.c
    source/io.c
    source/generator.c
)
target_include_directories(core PUBLIC include)

add_executable(LAB3 source/main.c)
target_link_libraries(LAB3 PRIVATE core)

enable_testing()
add_subdirectory(source/tests)

add_executable(graph graph/experiment.c)
target_link_libraries(graph PRIVATE core)
