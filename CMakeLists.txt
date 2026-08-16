cmake_minimum_required(VERSION 3.16)

project(estrella_abecedario VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib QUIET)

if(NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(estrella_abecedario
    src/main.cpp
    src/Game.cpp
)

target_include_directories(estrella_abecedario PRIVATE src)
target_link_libraries(estrella_abecedario PRIVATE raylib)

if (MSVC)
    target_compile_options(estrella_abecedario PRIVATE /W4)
else()
    target_compile_options(estrella_abecedario PRIVATE -Wall -Wextra -Wpedantic)
endif()
