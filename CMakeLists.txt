cmake_minimum_required(VERSION 4.4)

project(riptide LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(riptide_pch INTERFACE)
target_precompile_headers(riptide_pch INTERFACE
    <cstdlib>
    <print>
)

include(components.cmake)
add_subdirectory(client)