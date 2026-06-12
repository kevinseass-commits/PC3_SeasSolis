cmake_minimum_required(VERSION 3.16)
project(PC3_SeasSolis CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
include_directories(include/cc232_semana6)

add_executable(best_performances src/best_performances.cpp)
target_include_directories(best_performances PRIVATE include)

add_executable(best_performances_naive src/best_performances_naive.cpp)
target_include_directories(best_performances_naive PRIVATE include)

add_executable(demo_best_performances demos/demo_best_performances.cpp)
target_include_directories(demo_best_performances PRIVATE include)

enable_testing()

add_executable(test_best_performances tests/test_best_performances.cpp)
target_include_directories(test_best_performances PRIVATE include)

add_test(NAME TestBestPerformances COMMAND test_best_performances)
