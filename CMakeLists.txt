cmake_minimum_required(VERSION 3.10)

project(slip)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Library ---
add_library(slip_lib
    ${CMAKE_CURRENT_SOURCE_DIR}/source/slip.cpp
)
target_include_directories(slip_lib PUBLIC include)

# --- Tests ---
add_executable(slip_tests
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/tests.cpp
)

enable_testing()

find_package(GTest CONFIG REQUIRED)

target_link_libraries(slip_tests PRIVATE 
    slip_lib
    GTest::gtest_main   # or GTest::gmock_main, but NOT both
)

add_test(NAME SlipTests COMMAND slip_tests)
