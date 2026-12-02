cmake_minimum_required(VERSION 3.31..4.4)
project(advent2026)

set(CMAKE_CXX_STANDARD 26)

add_executable(advent2026 main.cpp
        Day.h
        helpers.h
        DayPicker.h
        Day01.h
        Day02.h
        Day03.h)
