cmake_minimum_required(VERSION 4.3)
project(BIngeTracker)

set(CMAKE_CXX_STANDARD 20)

add_executable(BIngeTracker main.cpp
        show.h
        tracker.h
        ui.h
        tracker.cpp)
