cmake_minimum_required(VERSION 3.23)

project(bitSimulatorC)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(bit_sim)
target_sources(bit_sim PRIVATE src/main.c)
target_compile_options(bit_sim PRIVATE -Wall -Wextra -Wpedantic)