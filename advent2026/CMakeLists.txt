cmake_minimum_required(VERSION 3.31..4.4)
project(advent2026)

set(CMAKE_CXX_STANDARD 26)

add_executable(${PROJECT_NAME} main.cpp
        Day.h
        helpers.h
        structures.h
        microwave/Microwave.cpp
        microwave/Microwave.h
        DayPicker.h
        Day01.h
        Day02.h
        Day03.h
        Day05.h
        Day07.h
        Day08.h)

find_package(OpenMP)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenMP::OpenMP_CXX)
