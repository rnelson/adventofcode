cmake_minimum_required(VERSION 3.31..4.4)
project(advent2026)

#set(CMAKE_C_COMPILER "/opt/rh/gcc-toolset-16/root/usr/bin/gcc")
set(CMAKE_CXX_COMPILER "/opt/rh/gcc-toolset-16/root/usr/bin/g++")
set(CMAKE_CXX_STANDARD 26)

add_executable(${PROJECT_NAME} main.cpp
        Day.h
        helpers.h
        DayPicker.h
        Day01.h
        Day02.h
        Day03.h
        structures.h
        Day04.h)

find_package(OpenMP)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenMP::OpenMP_CXX)
