cmake_minimum_required(VERSION 3.28)
project(CppExamples LANGUAGES C CXX)

# The two subprojects share this cache and can also be configured on their own.
set(CV AUTO CACHE STRING "Build OpenCV examples (AUTO, ON, OFF)")
set(SDL3 AUTO CACHE STRING "Build SDL3 examples (AUTO, ON, OFF)")
set(OPENNI2 AUTO CACHE STRING "Build the C++20 OpenNI2 example (AUTO, ON, OFF)")
set(EIGEN3 AUTO CACHE STRING "Build the C++23 Eigen example (AUTO, ON, OFF)")
foreach(option_name IN ITEMS CV SDL3 OPENNI2 EIGEN3)
    set_property(CACHE ${option_name} PROPERTY STRINGS AUTO ON OFF)
    if(NOT "${${option_name}}" MATCHES "^(AUTO|ON|OFF)$")
        message(FATAL_ERROR "${option_name} must be AUTO, ON, or OFF (got '${${option_name}}').")
    endif()
endforeach()

# CMake target names are global. The subprojects qualify these shared names.
set(cpp_examples_shared_targets delay fractal ranges)
add_subdirectory("C++20")

# The C++23 subproject registers its examples for both build entry points.
add_subdirectory("C++23")
