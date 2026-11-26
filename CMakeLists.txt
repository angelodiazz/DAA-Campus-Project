cmake_minimum_required(VERSION 3.20)

project(DAA_Campus_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(DAA_Campus_Project
        src/main.cpp
        src/graph.cpp
        src/min_heap.cpp
        src/routing.cpp
        src/tour.cpp
)

target_include_directories(DAA_Campus_Project PRIVATE include)

file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})