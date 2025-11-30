
cmake_minimum_required(VERSION 3.14)
project(Lab6BattleSim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Пути
include_directories(include)

# ---------------------------
# Сборка основной библиотеки
# ---------------------------
file(GLOB SRC_FILES src/*.cpp)
add_library(battle_lib ${SRC_FILES})

# ---------------------------
# GoogleTest
# ---------------------------
enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---------------------------
# Сборка тестов
# ---------------------------
file(GLOB TEST_FILES tests/*.cpp)

add_executable(run_tests ${TEST_FILES})
target_link_libraries(run_tests
    battle_lib
    gtest
    gtest_main
)

add_test(NAME AllTests COMMAND run_tests)
