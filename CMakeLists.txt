cmake_minimum_required(VERSION 3.16)
project(GraphTraversalBenchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -march=native -Wall -Wextra -DNDEBUG)
endif()

include_directories(include)

add_executable(graph_benchmark
    src/main.cpp
    src/generators.cpp
    src/benchmark.cpp
)

if(WIN32)
    target_link_libraries(graph_benchmark PRIVATE psapi)
endif()