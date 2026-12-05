cmake_minimum_required(VERSION 3.14)
project(MathLibConsumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(consumer_app main.cpp)
target_include_directories(consumer_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(consumer_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib/libmy_lib.so)
