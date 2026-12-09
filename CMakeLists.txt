# Custom options:
# - ENABLE_SANITIZERS: enable address sanitizers, not recommended in release builds
#

cmake_minimum_required(VERSION 4.4)

project(riptide LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_SANITIZERS OFF)

if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g -O0)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(riptide_pch INTERFACE)
target_precompile_headers(riptide_pch INTERFACE
    <cstdlib>
    <cstdint>
    <cstddef>
    <print>
    <stdexcept>
    <exception>
    <string>
    <vector>
    <span>
    <chrono>
    <string_view>
    <bit>
    <utility>
    <type_traits>
    <sys/socket.h>
    <unistd.h>
    <netdb.h>
    <string.h>
    <arpa/inet.h>
    <third_party/nlohmann/json.hpp>
)

add_library(tarwi INTERFACE)
target_include_directories(tarwi INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/tarwi
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(json INTERFACE)
target_include_directories(json INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/nlohmann
)

include(components.cmake)
add_subdirectory(client)