cmake_minimum_required(VERSION 3.20)
project(raytracer VERSION 1.0 LANGUAGES CXX)

option(RT_BUILD_TESTS "Build the unit tests" ON)
option(RT_BUILD_BENCHMARKS "Build the benchmarks" ON)
option(RT_ENABLE_ASAN "Build with AddressSanitizer (and UBSan outside MSVC)" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Warnings and sanitizers for our own targets, not for fetched dependencies.
add_library(rt_build_flags INTERFACE)
if(MSVC)
    target_compile_options(rt_build_flags INTERFACE /W4)
    if(RT_ENABLE_ASAN)
        target_compile_options(rt_build_flags INTERFACE /fsanitize=address)
    endif()
else()
    target_compile_options(rt_build_flags INTERFACE -Wall -Wextra -Wpedantic)
    if(RT_ENABLE_ASAN)
        set(sanitizer_flags -fsanitize=address,undefined -fno-sanitize-recover=undefined)
        target_compile_options(rt_build_flags INTERFACE ${sanitizer_flags} -fno-omit-frame-pointer)
        target_link_options(rt_build_flags INTERFACE ${sanitizer_flags})
    endif()
endif()

find_package(Threads REQUIRED)

add_library(rt
    src/camera.cpp
    src/image.cpp
    src/material.cpp
    src/options.cpp
    src/renderer.cpp
    src/scene.cpp
    src/scenes.cpp)
target_include_directories(rt PUBLIC include)
target_link_libraries(rt PUBLIC Threads::Threads PRIVATE rt_build_flags)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE rt rt_build_flags)

# silences a warning on newer CMake without raising the minimum
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
include(FetchContent)

if(RT_BUILD_TESTS)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    add_subdirectory(tests)
endif()

if(RT_BUILD_BENCHMARKS)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(benchmark
        URL https://github.com/google/benchmark/archive/refs/tags/v1.10.0.tar.gz)
    FetchContent_MakeAvailable(benchmark)
    add_subdirectory(bench)
endif()
