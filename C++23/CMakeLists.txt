cmake_minimum_required(VERSION 3.28)
project(Cpp23Examples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CV AUTO CACHE STRING "Build OpenCV examples (AUTO, ON, OFF)")
set(SDL3 AUTO CACHE STRING "Build SDL3/OpenGL examples (AUTO, ON, OFF)")
set(EIGEN3 AUTO CACHE STRING "Build the Eigen example (AUTO, ON, OFF)")
foreach(option_name IN ITEMS CV SDL3 EIGEN3)
    set_property(CACHE ${option_name} PROPERTY STRINGS AUTO ON OFF)
    if("${${option_name}}" STREQUAL "ON")
        set(${option_name}_find_mode REQUIRED)
    elseif("${${option_name}}" STREQUAL "AUTO")
        set(${option_name}_find_mode QUIET)
    elseif(NOT "${${option_name}}" STREQUAL "OFF")
        message(FATAL_ERROR "${option_name} must be AUTO, ON, or OFF (got '${${option_name}}').")
    endif()
endforeach()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# Use the directory path to distinguish nested examples with the same filename.
set(standalone_examples
    argx/main.cpp
    auto_copy/autocopy.cpp
    co_routine/shuffle.cpp
    count/lines.cpp
    delay/delay.cpp
    expected/main.cpp
    expected/ex1/main.cpp
    flat/flat.cpp
    iterator/main.cpp
    iterator/range_concepts/main.cpp
    lifetime/life.cpp
    multi_dim/dim.cpp
    perfect_forward/fwd.cpp
    println/print.cpp
    proc_words/proc.cpp
    ranges/scramble.cpp
    ranges/enumerate/main.cpp
    ranges/generator/main.cpp
    ranges/iota/main.cpp
    ranges/shuffle/main.cpp
    ranges/to/main.cpp
    ranges/zip/zip.cpp
    self/self.cpp
    span/span.cpp
    syncstream/ss.cpp
    wordsplit/main.cpp
    wordsplit/rev/main_rev.cpp
    wordsplit/shuffle/main_shuffle.cpp
    wordsplit/shuffle/uniq/main_shuffle.cpp
    wordsplit/single/main.cpp
    wordsplit/single/rev/main.cpp
)
set(threaded_examples delay println syncstream)
foreach(source IN LISTS standalone_examples)
    get_filename_component(example_directory "${source}" DIRECTORY)
    string(REPLACE "/" "_" output_name "${example_directory}")
    set(target "${output_name}")
    if(output_name IN_LIST cpp_examples_shared_targets)
        set(target "cpp23_${output_name}")
    endif()
    add_executable("${target}" "${source}")
    set_target_properties("${target}" PROPERTIES OUTPUT_NAME "${output_name}")
    if(output_name IN_LIST threaded_examples)
        target_link_libraries("${target}" PRIVATE Threads::Threads)
    endif()
endforeach()

include(CheckCXXSourceCompiles)
include(CMakePushCheckState)
set(stacktrace_probe "
    #include <stacktrace>
    int main() { return std::stacktrace::current().empty(); }
")
cmake_push_check_state(RESET)
check_cxx_source_compiles("${stacktrace_probe}" stacktrace_in_stdlib)
if(NOT stacktrace_in_stdlib)
    set(CMAKE_REQUIRED_LIBRARIES stdc++exp)
    check_cxx_source_compiles("${stacktrace_probe}" stacktrace_in_stdcxxexp)
endif()
cmake_pop_check_state()

if(stacktrace_in_stdlib OR stacktrace_in_stdcxxexp)
    add_executable(stacktrace stacktrace/main.cpp)
    if(NOT stacktrace_in_stdlib)
        target_link_libraries(stacktrace PRIVATE stdc++exp)
    endif()
else()
    message(STATUS "Skipping stacktrace (std::stacktrace is unavailable)")
endif()

if(NOT CV STREQUAL "OFF")
    find_package(OpenCV ${CV_find_mode} CONFIG COMPONENTS core imgcodecs)
    if(OpenCV_FOUND)
        set(fractal_target fractal)
        if(fractal_target IN_LIST cpp_examples_shared_targets)
            set(fractal_target cpp23_fractal)
        endif()
        add_executable("${fractal_target}" fractal/main.cpp)
        set_target_properties("${fractal_target}" PROPERTIES OUTPUT_NAME fractal)
        add_executable(mdspan mdspan/mdspan-main.cpp)
        foreach(target IN ITEMS "${fractal_target}" mdspan)
            target_include_directories("${target}" PRIVATE ${OpenCV_INCLUDE_DIRS})
            target_link_libraries("${target}" PRIVATE ${OpenCV_LIBS})
        endforeach()
        target_link_libraries("${fractal_target}" PRIVATE Threads::Threads)
    else()
        message(STATUS "Skipping fractal and mdspan (OpenCV development libraries unavailable)")
    endif()
else()
    message(STATUS "OpenCV examples disabled (CV=OFF)")
endif()

if(NOT SDL3 STREQUAL "OFF")
    find_package(SDL3 ${SDL3_find_mode} CONFIG)
    if(TARGET SDL3::SDL3)
        find_package(OpenGL ${SDL3_find_mode})
    endif()
    if(TARGET SDL3::SDL3 AND TARGET OpenGL::GL)
        foreach(example IN ITEMS ex1 ex2 ex3)
            set(example_directory "SDL3/GL4/${example}")
            set(target "SDL3_GL4_${example}")
            add_executable("${target}"
                "${example_directory}/src/main.cpp"
                "${example_directory}/glad/src/glad.cpp"
            )
            target_include_directories("${target}" PRIVATE "${example_directory}/glad/include")
            target_link_libraries("${target}" PRIVATE SDL3::SDL3 OpenGL::GL ${CMAKE_DL_LIBS})
            set_target_properties("${target}" PROPERTIES
                RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${example_directory}")

            if(NOT example STREQUAL "ex1")
                add_custom_target("${target}_assets"
                    COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different
                        "${CMAKE_CURRENT_SOURCE_DIR}/${example_directory}/shaders"
                        "$<TARGET_FILE_DIR:${target}>/shaders"
                    VERBATIM
                )
                add_dependencies("${target}" "${target}_assets")
            endif()
        endforeach()
        add_custom_command(TARGET SDL3_GL4_ex3_assets POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/SDL3/GL4/ex3/lost.bmp"
                "$<TARGET_FILE_DIR:SDL3_GL4_ex3>/lost.bmp"
            VERBATIM
        )
    else()
        message(STATUS "Skipping SDL3 examples (SDL3 or OpenGL development libraries unavailable)")
    endif()
else()
    message(STATUS "SDL3 examples disabled (SDL3=OFF)")
endif()

if(NOT EIGEN3 STREQUAL "OFF")
    find_package(Eigen3 ${EIGEN3_find_mode} CONFIG)
    if(TARGET Eigen3::Eigen)
        add_subdirectory(eigen_test)
    else()
        message(STATUS "Skipping eigen_test (Eigen development headers unavailable)")
    endif()
else()
    message(STATUS "Eigen example disabled (EIGEN3=OFF)")
endif()
