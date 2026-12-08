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
add_compile_options(
    -W
    -Wall
    -Wextra
    -Wpedantic
    -Wunused-parameter
    -Wshadow
    -Wuninitialized
)

# =========================
# Sources
# =========================
set(SRC
    # String
    string/asm_strlen.cpp
)
add_executable(${TARGET} ${SRC})

# =========================
# Dependencies
# =========================
target_link_libraries(${TARGET} PRIVATE libasmatic GTest::gtest GTest::gtest_main)

# =========================
# Modes
# =========================
target_compile_options(${TARGET} PRIVATE -g -ggdb3)
target_compile_options(${TARGET} PRIVATE $<$<CONFIG:Asan>:-fsanitize=address -fno-omit-frame-pointer>)
target_link_options(${TARGET} PRIVATE $<$<CONFIG:Asan>:-fsanitize=address>)

include(GoogleTest)
gtest_discover_tests(${TARGET})
