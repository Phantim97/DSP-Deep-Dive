cmake_minimum_required(VERSION 3.8)

project("DSP Theory" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

include_directories($ENV{LIBS_PATH}/matplotlib-cpp-master)
include_directories($ENV{PYTHON_310}/Lib/site-packages/numpy/core/include)

find_package(PythonInterp REQUIRED)
find_package(PythonLibs ${PYTHON_VERSION_MAJOR}.${PYTHON_VERSION_MINOR} EXACT REQUIRED)

add_executable(dsp-theory source.cpp "basics.cpp" "convolutions.h" "convolutions.cpp" "dft.h" "dft.cpp" "vec_util.h" "filters.h" "filters.cpp")

target_include_directories(dsp-theory PRIVATE ${PYTHON_INCLUDE_DIRS})
target_link_libraries(dsp-theory PRIVATE ${PYTHON_LIBRARIES})
target_link_libraries(dsp-theory PUBLIC OpenMP::OpenMP_CXX)