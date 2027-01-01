cmake_minimum_required(VERSION 3.20)
project(OrbisRoblox VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ORBISROBLOX_BUILD_TESTS "Build portable core self-tests" ON)

add_library(orbisroblox_core
    src/telemetry.cpp
    src/frame_pacing.cpp
    src/audio_monitor.cpp
)
target_include_directories(orbisroblox_core PUBLIC include)
target_compile_options(orbisroblox_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(orbisroblox src/main.cpp)
target_link_libraries(orbisroblox PRIVATE orbisroblox_core)

if(ORBISROBLOX_BUILD_TESTS)
    enable_testing()
    add_executable(orbisroblox_selftest tests/selftest.cpp)
    target_link_libraries(orbisroblox_selftest PRIVATE orbisroblox_core)
    add_test(NAME core_selftest COMMAND orbisroblox_selftest)
endif()
