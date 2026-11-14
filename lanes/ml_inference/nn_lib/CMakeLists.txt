cmake_minimum_required(VERSION 3.20)
project(nn_lib VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Keep Release optimization consistent for this project and fetched dependencies.
add_compile_options(
    "$<$<AND:$<CONFIG:Release>,$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang,IntelLLVM>>:-O2>"
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(nn_lib STATIC src/layer.cpp)
target_include_directories(nn_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

include(CTest)
include(FetchContent)

if(BUILD_TESTING)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_subdirectory(gtest)
    add_test(NAME tensor_tests COMMAND tensor_tests)
    add_test(NAME nn_lib_tests COMMAND nn_lib_tests)
endif()

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    googlebenchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googlebenchmark)

add_executable(conv2d_benchmark benchmark/conv2d_benchmark.cpp)
target_link_libraries(conv2d_benchmark PRIVATE nn_lib benchmark::benchmark_main)
