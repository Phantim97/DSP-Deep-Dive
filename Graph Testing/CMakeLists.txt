cmake_minimum_required(VERSION 3.8)

project("DSP Theory" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories($ENV{LIBS_PATH}/matplotlib-cpp-master)

#Resolve numpy headers
include_directories($ENV{PYTHON_39}/Lib/site-packages/numpy/core/include)

# Find Python Interpreter
find_package(PythonInterp REQUIRED)

# Find Python Header and Library (module is FindPythonLibs.cmake)
find_package(PythonLibs ${PYTHON_VERSION_MAJOR}.${PYTHON_VERSION_MINOR} EXACT REQUIRED)

add_executable(graph-test source.cpp)

# Include directory
target_include_directories(graph-test PRIVATE ${PYTHON_INCLUDE_DIRS})

# Link the Python Library (Note for Windows dll needs to be linked too)
target_link_libraries(graph-test PRIVATE ${PYTHON_LIBRARIES})