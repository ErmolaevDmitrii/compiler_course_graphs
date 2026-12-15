cmake_minimum_required(VERSION 3.20)

project(compiler_course_graphs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dag STATIC
    src/dag.cpp
)

target_include_directories(dag PUBLIC include)

add_library(cfg STATIC
    src/cfg.cpp
)

target_include_directories(cfg PUBLIC include)

target_link_libraries(cfg PUBLIC dag)

add_executable(compiler_course_graphs
    main.cpp
)

target_link_libraries(compiler_course_graphs PRIVATE cfg)
