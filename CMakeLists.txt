
cmake_minimum_required(VERSION 3.20)

project(dm-project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(STATIC ON CACHE BOOL "" FORCE)
set(TESTS OFF CACHE BOOL "" FORCE)
set(SAMPLES OFF CACHE BOOL "" FORCE)
set(BENCHMARKS OFF CACHE BOOL "" FORCE)
set(DOCUMENTATION OFF CACHE BOOL "" FORCE)

add_subdirectory(lib/xlnt EXCLUDE_FROM_ALL)

add_executable(dm-project
    ./main.cpp
)

target_link_libraries(dm-project PRIVATE xlnt)
