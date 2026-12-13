cmake_minimum_required(VERSION 3.24)

# vcpkg configuration needed to be placed before project
set(CMAKE_TOOLCHAIN_FILE
    "C:/Tools/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING ""
)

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

# Hardware configuration
set(NUM_COMPUTE_UNITS 8)
set(NUM_PES_PER_CU 4)
set(NUM_DDR 4)

# Directory for generated architecture files
set(GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
#this creates the path equivalent to ownhardware/build/generated
# GENERATED_DIR is simply the directory where CMake will store files that it creates automatically

file(MAKE_DIRECTORY "${GENERATED_DIR}")
#create the directory if it doesnt already exist

#configure_file() generates a file during CMake configuration.
#cmake reads the template and replaces @variable@ placeholders
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/architecture/hardware.yaml.in"
    "${GENERATED_DIR}/hardware.yaml"
    @ONLY
)

# OwnHardware static library
add_library(ownhardware STATIC
    hardware/src/HardwareConfig.cpp
    hardware/src/GraphUtils.cpp
)

find_package(yaml-cpp CONFIG REQUIRED)

target_include_directories(ownhardware
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/hardware/include"
    )
target_link_libraries(ownhardware
    PUBLIC
        yaml-cpp::yaml-cpp

)

# Main executable
add_executable(ownhardware_app
src/main.cpp
)

target_link_libraries(ownhardware_app
    PRIVATE
        ownhardware
)

add_executable(ownhardware_test
    tests/hardware_test.cpp
)
target_link_libraries(ownhardware_test
    PRIVATE
        ownhardware)
target_compile_definitions(ownhardware_test
    PRIVATE
        HARDWARE_CONFIG_PATH="${CMAKE_CURRENT_BINARY_DIR}/generated/hardware.yaml"
)