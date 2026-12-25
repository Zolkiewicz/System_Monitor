cmake_minimum_required(VERSION 3.16)
project(monitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(monitor
    src/main.cpp
    src/system_info.cpp
)

target_include_directories(monitor PRIVATE inc)