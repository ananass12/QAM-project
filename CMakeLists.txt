cmake_minimum_required(VERSION 3.10)

project(qam_project)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(qam_project
    src/main.cpp
    src/Modulator.cpp
    src/Demodulator.cpp
    src/AWGN.cpp
)