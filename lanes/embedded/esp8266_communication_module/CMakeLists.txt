cmake_minimum_required(VERSION 3.5)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT DEFINED ENV{IDF_PATH})
    message(FATAL_ERROR "Source common/tools/esp8266-rtos-sdk/env.sh from the repository root first.")
endif()

include("$ENV{IDF_PATH}/tools/cmake/project.cmake")
project(esp8266_communication_module)
