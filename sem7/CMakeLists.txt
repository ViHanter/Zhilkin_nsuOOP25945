cmake_minimum_required(VERSION 3.14)
project(Task7 LANGUAGES CXX)

if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build the Google Test suite" ON)

add_executable(main_app main.cpp)
add_executable(main_containers main_containers.cpp)
add_executable(main_input main_input.cpp)
add_executable(main_template main_template.cpp)

if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
