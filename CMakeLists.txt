cmake_minimum_required(VERSION 3.10)
project(lab3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-Wall")

include_directories(${CMAKE_SOURCE_DIR}/src)

add_executable(lab3_app
    src/main.cpp
    src/Figure.cpp
)

find_package(GTest REQUIRED)
add_executable(lab3_tests
    tests/figure_tests.cpp
    src/Figure.cpp
)
target_link_libraries(lab3_tests GTest::gtest_main)
