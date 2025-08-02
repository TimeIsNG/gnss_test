cmake_minimum_required(VERSION 3.14)
project(Muti_threadTest)

set(CMAKE_CXX_STANDARD 17)

# Optimization
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -O3")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -O3")

add_executable(Muti_threadTest main.cpp)

target_link_libraries(Muti_threadTest pthread)