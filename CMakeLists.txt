cmake_minimum_required(VERSION 3.10)

project(slip)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(GTest CONFIG REQUIRED)
find_package(etl CONFIG REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(slip bindings/slip_pybind.cpp)
target_include_directories(slip PRIVATE bindings)
target_link_libraries(slip PRIVATE slip_lib)

# --- Library ---
add_library(slip_lib
    ${CMAKE_CURRENT_SOURCE_DIR}/source/slip.cpp
)

target_include_directories(slip_lib PUBLIC include)

target_link_libraries(slip_lib
    PUBLIC
        etl::etl
)

# --- Tests ---
add_executable(slip_tests
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/tests.cpp
)

target_link_libraries(slip_tests PRIVATE 
    slip_lib
    GTest::gtest_main
)

enable_testing()
add_test(NAME SlipTests COMMAND slip_tests)
