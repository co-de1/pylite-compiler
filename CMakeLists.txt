
cmake_minimum_required(VERSION 3.20)

project(PyLiteCompiler
    VERSION 0.1.0
    DESCRIPTION "Educational compiler written in C++20 using LLVM"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Locate LLVM
find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "LLVM directory: ${LLVM_DIR}")

# LLVM configuration
include_directories(SYSTEM ${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

# Executable
add_executable(pylite
    src/main.cpp
)

# LLVM libraries
llvm_map_components_to_libnames(LLVM_LIBRARIES
    Core
    Support
)

target_link_libraries(pylite PRIVATE ${LLVM_LIBRARIES})

target_compile_options(pylite PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
