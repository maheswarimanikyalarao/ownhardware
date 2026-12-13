cmake_minimum_required(VERSION 3.24)

project(ownhardware
    VERSION 0.1.0
    DESCRIPTION "A custom hardware-aware tensor library"
    LANGUAGES CXX
)

# C++ configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build configuration
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Project-wide include directories
include_directories(
    ${PROJECT_SOURCE_DIR}
)

# Main executable
add_executable(ownhardware
src/main.cpp
)

