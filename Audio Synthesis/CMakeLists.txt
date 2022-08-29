cmake_minimum_required(VERSION 3.8)

project("DSP Theory" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable("synth" main.cpp olcNoiseMaker.h)
target_link_libraries("synth" PUBLIC winmm.lib)