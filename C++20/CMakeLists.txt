cmake_minimum_required(VERSION 3.28)
project(Cpp20Examples LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CV AUTO CACHE STRING "Build OpenCV examples (AUTO, ON, OFF)")
set(SDL3 AUTO CACHE STRING "Enable SDL3 support for the OpenNI2 example (AUTO, ON, OFF)")
set(OPENNI2 AUTO CACHE STRING "Enable OpenNI2 support for the depth camera example (AUTO, ON, OFF)")
foreach(option_name IN ITEMS CV SDL3 OPENNI2)
    set_property(CACHE ${option_name} PROPERTY STRINGS AUTO ON OFF)
    if(NOT "${${option_name}}" MATCHES "^(AUTO|ON|OFF)$")
        message(FATAL_ERROR "${option_name} must be AUTO, ON, or OFF (got '${${option_name}}').")
    endif()
endforeach()

if(NOT CV STREQUAL "OFF")
    set(opencv_components core imgproc imgcodecs highgui videoio)
    if(CV STREQUAL "ON")
        find_package(OpenCV REQUIRED CONFIG COMPONENTS ${opencv_components})
    else()
        find_package(OpenCV QUIET CONFIG COMPONENTS ${opencv_components})
    endif()
endif()

if(SDL3 STREQUAL "ON")
    find_package(SDL3 REQUIRED CONFIG)
elseif(SDL3 STREQUAL "AUTO" AND OpenCV_FOUND AND NOT CV STREQUAL "OFF"
       AND NOT OPENNI2 STREQUAL "OFF" AND UNIX)
    find_package(SDL3 QUIET CONFIG)
endif()

if(OPENNI2 STREQUAL "ON" OR
   (OPENNI2 STREQUAL "AUTO" AND OpenCV_FOUND AND NOT CV STREQUAL "OFF"
    AND NOT SDL3 STREQUAL "OFF" AND UNIX))
    find_path(OPENNI2_INCLUDE_DIR OpenNI.h
        HINTS ENV OPENNI2_INCLUDE
        PATH_SUFFIXES openni2 OpenNI2 Include sdk/Include)
    find_library(OPENNI2_LIBRARY NAMES OpenNI2
        HINTS ENV OPENNI2_REDIST
        PATH_SUFFIXES lib libs sdk/libs)
    if(OPENNI2 STREQUAL "ON" AND (NOT OPENNI2_INCLUDE_DIR OR NOT OPENNI2_LIBRARY))
        message(FATAL_ERROR
            "OPENNI2=ON requires OpenNI2. Set OPENNI2_INCLUDE_DIR and OPENNI2_LIBRARY to your SDK paths.")
    endif()
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# Each standalone example lives in its own directory. Use the directory
# path to distinguish nested examples that reuse names such as main.cpp.
set(standalone_examples
    argz/main.cpp
    argz/copy-move/test.cpp
    argz/example1/test.cpp
    argz/wstring_type/type.cpp
    barrier/barrier.cpp
    bin2cpp/bin2cpp.cpp
    bin2cpp/testprog/main.cpp
    bit/bit.cpp
    compile_time/ct.cpp
    compile_time/example1/ex1.cpp
    compile_time/example2/ct.cpp
    compile_time/example3/ex.cpp
    concepts/ex1/req.cpp
    concepts/ex2/requires.cpp
    concepts/ex3/r.cpp
    concepts/ex4/test.cpp
    concepts/ex5/concept.cpp
    concepts/ex6_echo/echo.cpp
    concepts/ex7_writeln/w.cpp
    concurrency/sem.cpp
    concurrency/ex1/semaphore.cpp
    concurrency/ex2/ex2.cpp
    constexpr/constexpr.cpp
    constexpr/example1/constexpr.cpp
    constexpr/example2/main.cpp
    coroutine/co.cpp
    coroutine/example1/co.cpp
    coroutine/example2/co.cpp
    coroutine/tokenizer/main.cpp
    coroutine/tokenizer/ex1/main.cpp
    coroutine/tokenizer/ex2/search_file.cpp
    coroutine/tokenizer/test/test.cpp
    crunch-code/crunch.cpp
    delay/delay.cpp
    echo_text/echo.cpp
    format/format.cpp
    jthread/thread.cpp
    jthread/ex1/t.cpp
    jthread/ex2/t.cpp
    jthread/ex3/threads.cpp
    jthread/ex4/jt.cpp
    jthread/ex5/buffer.cpp
    lambda/lambda.cpp
    lambda/example1/lambda.cpp
    lambda/example2/lamba.cpp
    latch/latch-ex.cpp
    mingw_deploy/main.cpp
    nttp/nttp.cpp
    nttp/example1/ex1.cpp
    nttp/example2/lambda.cpp
    ranges/range.cpp
    ranges/example1/range.cpp
    ranges/example2/example.cpp
    ranges/example3/range.cpp
    ranges/example4/span.cpp
    reflection/reflection.cpp
    semaphore/semaphore.cpp
    spaceship/spaceship.cpp
    spaceship/Example/spaceship.cpp
    static-main/main.cpp
    string_printf/string_printf.cpp
)
foreach(source IN LISTS standalone_examples)
    get_filename_component(example_directory "${source}" DIRECTORY)
    string(REPLACE "/" "_" output_name "${example_directory}")
    set(target "${output_name}")
    if(output_name IN_LIST cpp_examples_shared_targets)
        set(target "cpp20_${output_name}")
    endif()
    add_executable("${target}" "${source}")
    set_target_properties("${target}" PROPERTIES OUTPUT_NAME "${output_name}")
    if(example_directory MATCHES "^(barrier|concurrency|jthread|latch|semaphore)(/|$)")
        target_link_libraries("${target}" PRIVATE Threads::Threads)
    endif()
endforeach()

add_subdirectory(html-extract)

add_library(cxx_scan STATIC scanner/scanner.cpp scanner/types.cpp scanner/string_buffer.cpp)
target_include_directories(cxx_scan PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/scanner")

add_executable(scanner scanner/main.cpp scanner/html.cpp)
target_link_libraries(scanner PRIVATE cxx_scan)

# Mirror the installed header layout for the scanner's consumer example.
foreach(header IN ITEMS scanner.hpp string_buffer.hpp types.hpp)
    configure_file("scanner/${header}" "include/cxx_scan/${header}" COPYONLY)
endforeach()
add_executable(scanner_testprog scanner/testprog/main.cpp)
target_include_directories(scanner_testprog PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/include")
target_link_libraries(scanner_testprog PRIVATE cxx_scan)

add_library(etl STATIC scanner/ETL/libetl/libetl.c)
add_executable(ETL_C
    scanner/ETL/main.cpp
    scanner/ETL/parser.cpp
    scanner/ETL/test.cpp
    scanner/ETL/ir.cpp
    scanner/ETL/debug.cpp
)
target_link_libraries(ETL_C PRIVATE cxx_scan)

if(CMAKE_CXX_SCANDEP_SOURCE AND CMAKE_GENERATOR MATCHES "^Ninja|^Visual Studio 17")
    add_executable(modules modules/main.cpp)
    set_property(TARGET modules PROPERTY CXX_SCAN_FOR_MODULES ON)
    target_sources(modules PRIVATE FILE_SET CXX_MODULES FILES modules/mod.cpp)
else()
    message(STATUS "Skipping modules example (requires C++ module scanning and Ninja or Visual Studio 2022)")
endif()

find_package(SDL2 QUIET CONFIG)
find_package(SDL2_ttf QUIET CONFIG)
if(TARGET SDL2::SDL2)
    add_executable(random_pixels random_pixels/main.cpp)
    target_link_libraries(random_pixels PRIVATE
        $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main> SDL2::SDL2)
    if(TARGET SDL2_ttf::SDL2_ttf)
        add_executable(MatrixRainApp matrix.code.emulator/matrix.cpp)
        target_link_libraries(MatrixRainApp PRIVATE
            $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main> SDL2::SDL2 SDL2_ttf::SDL2_ttf)

        add_executable(MasterX
            MasterX/src/main.cpp
            MasterX/src/window.cpp
            MasterX/src/splash.cpp
            MasterX/src/dimension.cpp
            MasterX/src/terminal.cpp
            MasterX/src/mx_controls.cpp
            MasterX/src/mx_window.cpp
            MasterX/src/mx_system_bar.cpp
            MasterX/src/mx_event.cpp
        )
        target_link_libraries(MasterX PRIVATE
            $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main> SDL2::SDL2 SDL2_ttf::SDL2_ttf
            Threads::Threads)
    else()
        message(STATUS "Skipping MatrixRainApp and MasterX (SDL2_ttf unavailable)")
    endif()
else()
    message(STATUS "Skipping random_pixels, MatrixRainApp, and MasterX (SDL2 unavailable)")
endif()

if(CV STREQUAL "OFF")
    message(STATUS "OpenCV examples disabled (CV=OFF)")
elseif(NOT OpenCV_FOUND)
    message(STATUS "Skipping OpenCV examples (OpenCV development libraries unavailable)")
else()
    set(fractal_target fractal)
    if(fractal_target IN_LIST cpp_examples_shared_targets)
        set(fractal_target cpp20_fractal)
    endif()
    add_executable("${fractal_target}" fractal/main.cpp)
    set_target_properties("${fractal_target}" PROPERTIES OUTPUT_NAME fractal)
    add_executable(image_convert image_convert/conv.cpp)
    add_executable(pattern pattern/main.cpp)
    add_executable(pattern_camera pattern/camera/camera.cpp)
    add_executable(pattern_video pattern/video/video.cpp)
    add_executable(spaceship_PixelSort spaceship/PixelSort/pixelsort.cpp)
    foreach(target IN ITEMS "${fractal_target}" image_convert pattern pattern_camera pattern_video spaceship_PixelSort)
        target_include_directories("${target}" PRIVATE ${OpenCV_INCLUDE_DIRS})
        target_link_libraries("${target}" PRIVATE ${OpenCV_LIBS})
    endforeach()
    target_link_libraries("${fractal_target}" PRIVATE Threads::Threads)

    if(UNIX AND NOT SDL3 STREQUAL "OFF" AND TARGET SDL3::SDL3
       AND NOT OPENNI2 STREQUAL "OFF" AND OPENNI2_INCLUDE_DIR AND OPENNI2_LIBRARY)
        add_executable(openni2_GL4
            openni2/GL4/main.cpp
            openni2/GL4/src/cmx_gl.c
            openni2/GL4/src/glad.c
        )
        target_include_directories(openni2_GL4 PRIVATE
            openni2/GL4/include "${OPENNI2_INCLUDE_DIR}" ${OpenCV_INCLUDE_DIRS})
        target_link_libraries(openni2_GL4 PRIVATE
            SDL3::SDL3 "${OPENNI2_LIBRARY}" ${OpenCV_LIBS} ${CMAKE_DL_LIBS})
    else()
        message(STATUS "Skipping openni2_GL4 (requires a Unix platform, SDL3, and OpenNI2)")
    endif()
endif()
