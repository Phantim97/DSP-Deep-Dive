# Tests, built on their own so the main build (Windows, Python, JUCE) is not needed:
#   cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.14)
project(DSPTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()
find_package(OpenMP)

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_executable(test_dft test_dft.cpp ${ROOT}/DSP/dft.cpp)
target_include_directories(test_dft PRIVATE ${ROOT}/DSP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(test_dft PRIVATE OpenMP::OpenMP_CXX)
endif()

add_executable(test_filters test_filters.cpp ${ROOT}/DSP/filters.cpp)
target_include_directories(test_filters PRIVATE ${ROOT}/DSP)

add_executable(test_biquad test_biquad.cpp)
target_include_directories(test_biquad PRIVATE "${ROOT}/Test Plugin")

add_executable(test_filter_analysis test_filter_analysis.cpp)
target_include_directories(test_filter_analysis PRIVATE "${ROOT}/Filter Analysis")

foreach(t test_dft test_filters test_biquad test_filter_analysis)
    add_test(NAME ${t} COMMAND ${t})
endforeach()
