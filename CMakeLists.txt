cmake_minimum_required(VERSION 3.28)
project(cpp_study LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra)

add_subdirectory(setup)
add_subdirectory(exercises/ch01)
add_subdirectory(exercises/ch02)
add_subdirectory(exercises/ch03)
