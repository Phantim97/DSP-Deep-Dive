cmake_minimum_required(VERSION 3.8)

project("DSP Theory" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

add_executable(dsp-theory source.cpp "basics.cpp" "convolutions.h" "convolutions.cpp")