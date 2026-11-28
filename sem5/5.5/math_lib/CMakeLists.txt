cmake_minimum_required(VERSION 3.14)
project(my_lib LANGUAGES CXX)

add_library(my_lib SHARED hypo.cpp)
target_include_directories(my_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(my_lib PUBLIC cxx_std_17)
