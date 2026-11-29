
cmake_minimum_required(VERSION 3.20)
project(music_snatcher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(snatcher
    src/main.cpp
    src/download/downloader.cpp
    src/config/config.cpp
    src/ui/menu.cpp
    src/utils/logger.cpp
    src/ui/options.cpp
)

target_include_directories(snatcher PRIVATE
    ${CMAKE_SOURCE_DIR}/src/headers
)

target_compile_options(snatcher PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
)

target_compile_definitions(snatcher PRIVATE
    PROJECT_DIR="${CMAKE_SOURCE_DIR}"
)
find_package(Curses REQUIRED)

target_include_directories(snatcher PRIVATE
    ${CMAKE_SOURCE_DIR}/src/headers
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(snatcher PRIVATE
    ${CURSES_LIBRARIES}
)
