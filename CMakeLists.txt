cmake_minimum_required(VERSION 3.8)

project("DSP Theory" LANGUAGES CXX)

add_subdirectory("Filter Analysis")
add_subdirectory("Test Plugin")
add_subdirectory("Graph Testing")
add_subdirectory("DSP")

# We will restict to only msvc_x86 due to winmm.lib failing in clang and/or x64
IF (CMAKE_SIZEOF_VOID_P EQUAL 4 AND MSVC)
	add_subdirectory("Audio Synthesis")
endif()