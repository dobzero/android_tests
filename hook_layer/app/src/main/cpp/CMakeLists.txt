
cmake_minimum_required(VERSION 4.0)

project(fib_native)
enable_language(ASM)
add_library(fib_native SHARED native-lib.cpp trouble.asm)

add_library(hook_installer SHARED hook_layer_installer.cpp)

add_subdirectory(hook_layer)

target_link_libraries(fib_native android log)
target_link_libraries(hook_installer hook_layer)