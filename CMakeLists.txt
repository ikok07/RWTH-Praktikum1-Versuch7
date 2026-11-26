cmake_minimum_required(VERSION 4.3)
project(versuch06_main)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(versuch06_main
        include/Student.h
        src/main.cpp
        src/Student.cpp)
