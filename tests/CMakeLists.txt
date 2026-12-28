set(TARGET unit_tests)

# =========================
# Compilateur & Standard
# =========================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}) # TARGET destination

# =========================
# Requirement
# =========================
find_package(GTest REQUIRED) # Used for the unit tests

# =========================
# Warnings
# =========================
add_compile_options( # C++ only: the NASM helpers of tests/tools keep the flags of the library
    $<$<COMPILE_LANGUAGE:CXX>:-W>
    $<$<COMPILE_LANGUAGE:CXX>:-Wall>
    $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-Wpedantic>
    $<$<COMPILE_LANGUAGE:CXX>:-Wunused-parameter>
    $<$<COMPILE_LANGUAGE:CXX>:-Wshadow>
    $<$<COMPILE_LANGUAGE:CXX>:-Wuninitialized>
)

# =========================
# Sources
# =========================
set(SRC
    # Tools (NASM helpers: calling convention probes, constants of the .inc files)
    tools/abi.asm
    tools/constants.asm
    tools/macro.asm

    # Global
    start/start.cpp

    # Headers (asmatic.h)
    headers/asmatic.cpp

    # Include files (.inc)
    inc/constants.cpp
    inc/macro.cpp

    # Exception
    exception/fatal.cpp

    # String
    string/len.cpp

    # Array
    array/len.cpp
    array/call.cpp
    array/call2.cpp
)
add_executable(${TARGET} ${SRC})

# Program started by the _start of libasmatic (no libc, static, non-PIE), run by start/start.cpp
add_executable(start_program start/program.cpp)
set_target_properties(start_program PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} # not at the root, only used by the tests
    POSITION_INDEPENDENT_CODE OFF
)
target_compile_options(start_program PRIVATE
    -ffreestanding -fno-exceptions -fno-rtti -fno-stack-protector -fno-builtin -fno-pie
    -fno-omit-frame-pointer -O0 -Wno-main
)
target_link_options(start_program PRIVATE -nostdlib -nostartfiles -static)

# Programs started by the _start of libasmatic that use the tls (thread_local, stack canary), run by start/start.cpp
#   add_tls_program(<name> <link mode> [definitions of start/tls.cpp...])
function(add_tls_program NAME MODE)
    add_executable(${NAME} start/tls.cpp)
    set_target_properties(${NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}) # only used by the tests
    target_compile_definitions(${NAME} PRIVATE ${ARGN})
    target_compile_options(${NAME} PRIVATE
        -ffreestanding -fno-exceptions -fno-rtti -fstack-protector-all -fno-builtin
        $<IF:$<STREQUAL:${MODE},-static>,-fno-pie,-fPIE> -O0 -Wno-main
    )
    target_link_options(${NAME} PRIVATE -nostdlib -nostartfiles ${MODE})
    target_link_libraries(${NAME} PRIVATE asmatic)
    add_dependencies(${TARGET} ${NAME})
endfunction()
add_tls_program(tls_static -static)
add_tls_program(tls_static_pie -static-pie)
add_tls_program(tls_pie -pie)
add_tls_program(tls_none -static TLS_NONE)                    # no thread_local: no PT_TLS header
add_tls_program(tls_no_random -static TLS_NONE TLS_NO_RANDOM) # AT_RANDOM hidden: canary from the cpu counter
add_tls_program(tls_full -static TLS_BYTES=4032)              # TLS_SIZE - TCB_SIZE
add_tls_program(tls_too_big -static TLS_BYTES=4033)
add_tls_program(tls_too_aligned -static TLS_BYTES=4 TLS_ALIGNMENT=128) # over TLS_ALIGN
target_link_options(tls_no_random PRIVATE -Wl,-e,tls_entry)

# Program started by the _start of the libc (crt1.o), linked with the library without _start (asmatic_pruned)
add_executable(pruned_program pruned/program.cpp)
set_target_properties(pruned_program PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}) # only used by the tests
target_compile_options(pruned_program PRIVATE -fno-builtin -Wno-main)

# =========================
# Dependencies
# =========================
# Asan: library without _start (the ASan runtime pulls start.asm, its _start clashes with the one of the libc)
# To do the same in Debug: $<CONFIG:Asan,Debug>
target_link_libraries(${TARGET} PRIVATE $<IF:$<CONFIG:Asan>,asmatic_pruned,asmatic> GTest::gtest GTest::gtest_main)
target_link_libraries(start_program PRIVATE asmatic)
target_link_libraries(pruned_program PRIVATE asmatic_pruned)
target_include_directories(${TARGET} PRIVATE ${CMAKE_SOURCE_DIR}/include/asmatic-asm) # tools/constants.asm: %include "utils/limits.inc"
target_compile_definitions(${TARGET} PRIVATE TESTS_START_PROGRAM="$<TARGET_FILE:start_program>" TESTS_TLS_PROGRAM="${CMAKE_CURRENT_BINARY_DIR}/tls_")
add_dependencies(${TARGET} start_program)

# =========================
# Modes
# =========================
target_compile_options(${TARGET} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-g -ggdb3 -fno-builtin-strlen>) # the asm strlen must be called (no folding of the compiler)
target_compile_options(${TARGET} PRIVATE $<$<AND:$<CONFIG:Asan>,$<COMPILE_LANGUAGE:CXX>>:-fsanitize=address -fno-omit-frame-pointer>)
target_link_options(${TARGET} PRIVATE $<$<CONFIG:Asan>:-fsanitize=address>)
if(CMAKE_BUILD_TYPE STREQUAL "Asan")
    # The ASan runtime defines a weak strlen (interceptor): the one of libasmatic.a would never be pulled from the archive,
    # its object is linked directly instead (a strong symbol wins over the interceptor)
    target_sources(${TARGET} PRIVATE ${CMAKE_SOURCE_DIR}/src/asmatic/string/len.asm)
endif()

include(GoogleTest)
gtest_discover_tests(${TARGET})

# asmatic.h with every section before the C++ standard headers, and in C: compiled only (a compile error fails the test)
set(HEADERS_FLAGS -fsyntax-only -Wall -Wextra -Werror -I${CMAKE_SOURCE_DIR}/include -I${CMAKE_BINARY_DIR}/generated)
add_test(NAME AsmaticH.BeforeTheStandardHeaders COMMAND ${CMAKE_CXX_COMPILER} -std=c++20 ${HEADERS_FLAGS} ${CMAKE_CURRENT_SOURCE_DIR}/headers/std.cpp)
add_test(NAME AsmaticH.CompilesAsC COMMAND ${CMAKE_CXX_COMPILER} -x c -std=c11 ${HEADERS_FLAGS} ${CMAKE_CURRENT_SOURCE_DIR}/headers/c.c)

# Library without _start: no symbol of the runtime, and a program of the libc linked with it
add_test(NAME Pruned.NoRuntime COMMAND ${CMAKE_COMMAND} -DNM=${CMAKE_NM} -DLIB=$<TARGET_FILE:asmatic_pruned> -P ${CMAKE_CURRENT_SOURCE_DIR}/tools/pruned.cmake)
add_test(NAME Pruned.LinksWithTheLibcStart COMMAND pruned_program)
