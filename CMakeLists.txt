cmake_minimum_required(VERSION 3.20)
project(music_snatcher CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(snatcher
    src/downloader.cpp
    src/main.cpp
)

target_compile_options(snatcher PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(snatcher PRIVATE
    PROJECT_DIR="${CMAKE_SOURCE_DIR}"
)
