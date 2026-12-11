cmake_minimum_required(VERSION 3.20)
set(TARGET asmatic)
if(NOT DEFINED CMAKE_CXX_COMPILER)
    set(CMAKE_CXX_COMPILER clang++) # Unit tests only (the library is pure NASM), -DCMAKE_CXX_COMPILER wins
endif()
if(NOT DEFINED CMAKE_ASM_NASM_COMPILER AND EXISTS ${CMAKE_SOURCE_DIR}/bin/nasm)
    set(CMAKE_ASM_NASM_COMPILER ${CMAKE_SOURCE_DIR}/bin/nasm) # Static nasm of the repository (bin/README.md), -DCMAKE_ASM_NASM_COMPILER wins
endif()
project(${TARGET} VERSION 0.5.0 LANGUAGES ASM_NASM)

# =========================
# Options
# =========================
# Package content: the static library (-op / -db / -as) and its headers + CMake config (-dev)
option(LIBASMATIC_PACKAGE_DEV "Package the public headers and the CMake config (libasmatic-dev)" ON)

# Package building (set by the package_release target)
option(LIBASMATIC_DEV_PACKAGE "Build development package only" OFF)
option(LIBASMATIC_PACKAGE "Build global package" OFF)
option(LIBASMATIC_STABLE_RELEASE "Channel as stable release" OFF)
option(BUILD_TESTS "Build unit tests" OFF)

if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    message(FATAL_ERROR "libasmatic is written in NASM x86-64: '${CMAKE_SYSTEM_PROCESSOR}' is not supported")
endif()

string(REGEX REPLACE "^lib" "" LIB_NAME ${TARGET}) # libasmatic.a, never liblibasmatic.a

# Package names: lower case and '-' instead of '_' (Debian / Arch naming)
string(TOLOWER "${TARGET}" PACKAGE_TARGET)
string(REPLACE "_" "-" PACKAGE_TARGET "${PACKAGE_TARGET}")
string(REGEX REPLACE "^lib" "" PACKAGE_LIB_TARGET "${PACKAGE_TARGET}")

# =========================
# Compilateur & Standard
# =========================
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64) # Linux x86-64 (System V ABI)
set(CMAKE_SIZEOF_VOID_P 8) # Not detected for NASM: needed by GNUInstallDirs (lib64 on Fedora)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}) # TARGET destination (unit_tests)
set(CMAKE_POSITION_INDEPENDENT_CODE ON) # The sources are written PIC ('default rel', 'wrt ..plt'): linkable in a PIE

# =========================
# Requirement
# =========================
include(GNUInstallDirs) # load variable used for installation (and the INSTALL_INTERFACE include dir)
find_program(CCACHE_PROGRAM ccache) # Used for cache during compilation (C++ tests, ccache can't cache NASM)
if (CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

# =========================
# Warnings
# =========================
add_compile_options(
    $<$<COMPILE_LANGUAGE:ASM_NASM>:-w+all>
    $<$<COMPILE_LANGUAGE:ASM_NASM>:-w-reloc> # every extern symbol is a "section-crossing relocation": expected, the linker resolves it
    $<$<COMPILE_LANGUAGE:ASM_NASM>:-w+error=label-orphan>
)

# =========================
# Sources
# =========================
set(SRC
    # Global
    src/asmatic/start.asm

    # String
    src/asmatic/string/len.asm

    # Array
    src/asmatic/array/len.asm
    src/asmatic/array/call.asm
    src/asmatic/array/call2.asm
)

add_library(${TARGET} STATIC ${SRC})

# =========================
# Special Targets
# =========================
if(BUILD_TESTS)
    enable_language(CXX)
    enable_testing()
    add_subdirectory(tests)
endif()

# =========================
# Release (build Debug, Asan & Optimized)
# =========================
add_custom_target(release
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Debug
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Asan
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Optimized
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --parallel
    COMMENT "Building the debug versions Debug & Asan (lib${LIB_NAME}_debug.a, lib${LIB_NAME}_asan.a) and the Optimized one (lib${LIB_NAME}.a)"
    VERBATIM
)
add_custom_target(install_release
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Debug
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target install --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Asan
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target install --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Optimized
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target install --parallel
    COMMENT "Installing the debug versions Debug & Asan and the Optimized one"
    VERBATIM
)

# Packages: one build per variant (-db, -as, -op), then the headers (-dev*) and the global one
set(PACKAGE_DEV_COMMANDS "")
if(LIBASMATIC_PACKAGE_DEV)
    list(APPEND PACKAGE_DEV_COMMANDS
        COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Optimized -DLIBASMATIC_DEV_PACKAGE=ON -DLIBASMATIC_PACKAGE=OFF
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target package --parallel
    )
endif()

add_custom_target(package_release
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Debug -DLIBASMATIC_DEV_PACKAGE=OFF -DLIBASMATIC_PACKAGE=OFF
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target package --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Asan -DLIBASMATIC_DEV_PACKAGE=OFF -DLIBASMATIC_PACKAGE=OFF
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target package --parallel
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Optimized -DLIBASMATIC_DEV_PACKAGE=OFF -DLIBASMATIC_PACKAGE=OFF
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target package --parallel
    ${PACKAGE_DEV_COMMANDS}
    COMMAND ${CMAKE_COMMAND} -S ${CMAKE_SOURCE_DIR} -B ${CMAKE_BINARY_DIR} -DCMAKE_BUILD_TYPE=Optimized -DLIBASMATIC_DEV_PACKAGE=OFF -DLIBASMATIC_PACKAGE=ON
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target package --parallel
    COMMENT "Building the packages: the variants -db, -as, -op, the headers -dev* and the global one"
    VERBATIM
)

# =========================
# Includes
# =========================
target_include_directories(${TARGET}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/generated> # version.h generated below
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/${TARGET}-asm # the library sources: %include "exception/define.inc"
)

# =========================
# Headers configuration
# =========================

# version injection using @VAR@ (asmatic/version.h)
set(LIBASMATIC_VERSION "v${PROJECT_VERSION}")
configure_file(
    ${CMAKE_SOURCE_DIR}/include/${TARGET}/version.h.in
    ${CMAKE_BINARY_DIR}/generated/${TARGET}/version.h
    @ONLY
)

# =========================
# Modes
# =========================
set_target_properties(${TARGET} PROPERTIES
    OUTPUT_NAME "${LIB_NAME}$<$<CONFIG:Debug>:_debug>$<$<CONFIG:Asan>:_asan>"
    EXPORT_NAME ${TARGET} # find_package(asmatic): asmatic::asmatic
)

# NASM is not instrumented by AddressSanitizer: Asan = Debug symbols, for the programs built with -fsanitize=address
target_compile_options(${TARGET} PRIVATE
    $<$<CONFIG:Debug,Asan>:-g>
    $<$<CONFIG:Debug,Asan>:-Fdwarf>
    $<$<CONFIG:Optimized>:-Ox>
)

# =========================
# Installation
# =========================
if(NOT LIBASMATIC_PACKAGE)
include(CMakePackageConfigHelpers)

# Library (component lib) and its export (component headers: find_package(asmatic CONFIG REQUIRED))
install(TARGETS ${TARGET}
    EXPORT ${TARGET}Targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} COMPONENT lib
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

if(LIBASMATIC_PACKAGE_DEV)
    # license
    install(
        FILES ${CMAKE_SOURCE_DIR}/LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/${TARGET}
        COMPONENT headers
    )

    # header (.h for C / C++, .inc for the NASM users: same directory, same install, same -I)
    install(DIRECTORY include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        COMPONENT headers
        PATTERN "*.in" EXCLUDE
    )
    install(DIRECTORY ${CMAKE_BINARY_DIR}/generated/ # asmatic/version.h
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        COMPONENT headers
    )

    # CMake setup for find_package(asmatic CONFIG REQUIRED)
    set(CONFIG_INSTALL_DIR
        ${CMAKE_INSTALL_LIBDIR}/cmake/${TARGET}
    )

    install(EXPORT ${TARGET}Targets
        FILE ${TARGET}Targets.cmake
        NAMESPACE ${TARGET}::
        DESTINATION ${CONFIG_INSTALL_DIR}
    )

    # Depends on the 'CMakeFiles/Export' path (one config file per variant: -dev-db, -dev-as, -dev-op)
    set(EXPORT_PATH "CMakeFiles/Export")
    if(LIBASMATIC_DEV_PACKAGE)
        # main-headers
        file(GLOB_RECURSE LIBASMATIC_EXPORT_FILES "${CMAKE_BINARY_DIR}/${EXPORT_PATH}/*/${TARGET}Targets.cmake")
        install(
            FILES ${LIBASMATIC_EXPORT_FILES}
            DESTINATION ${CONFIG_INSTALL_DIR}
            COMPONENT headers
        )

        # sub-headers
        file(GLOB_RECURSE LIBASMATIC_EXPORT_FILES "${CMAKE_BINARY_DIR}/${EXPORT_PATH}/*/${TARGET}Targets-debug.cmake")
        install(
            FILES ${LIBASMATIC_EXPORT_FILES}
            DESTINATION ${CONFIG_INSTALL_DIR}
            COMPONENT headers-db
        )
        file(GLOB_RECURSE LIBASMATIC_EXPORT_FILES "${CMAKE_BINARY_DIR}/${EXPORT_PATH}/*/${TARGET}Targets-asan.cmake")
        install(
            FILES ${LIBASMATIC_EXPORT_FILES}
            DESTINATION ${CONFIG_INSTALL_DIR}
            COMPONENT headers-as
        )
        file(GLOB_RECURSE LIBASMATIC_EXPORT_FILES
            "${CMAKE_BINARY_DIR}/${EXPORT_PATH}/*/${TARGET}Targets-optimized.cmake"
            "${CMAKE_BINARY_DIR}/${EXPORT_PATH}/*/${TARGET}Targets-noconfig.cmake" # No config select optimized by default
        )
        install(
            FILES ${LIBASMATIC_EXPORT_FILES}
            DESTINATION ${CONFIG_INSTALL_DIR}
            COMPONENT headers-op
        )
    endif()

    configure_package_config_file(
        ${CMAKE_SOURCE_DIR}/cmake/package/Config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/${TARGET}Config.cmake
        INSTALL_DESTINATION ${CONFIG_INSTALL_DIR}
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/${TARGET}ConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )

    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/${TARGET}Config.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/${TARGET}ConfigVersion.cmake
        DESTINATION ${CONFIG_INSTALL_DIR}
        COMPONENT headers
    )
endif()

endif()
# =========================
# Utils
# =========================
add_custom_target(get_unregistered_files
    COMMAND bash ${CMAKE_SOURCE_DIR}/cmake/scripts/check_files.sh unregistered ${SRC}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

# =========================
# Package Building
# =========================
set(CPACK_PACKAGE_VENDOR "TsukiNi22")
set(CPACK_PACKAGE_CONTACT "xartania.contact@gmail.com")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_SOURCE_DIR}/LICENSE")

set(CPACK_GENERATOR "RPM;DEB")
set(CPACK_PROJECT_CONFIG_FILE "${CMAKE_SOURCE_DIR}/cmake/package/CPackProjectConfig.cmake") # install prefix per generator

# Arch Linux (pacman): CPack External generator, one .pkg.tar.zst per component written by cmake/package/CPackArch.cmake
find_program(BSDTAR_PROGRAM bsdtar)
if(BSDTAR_PROGRAM)
    list(APPEND CPACK_GENERATOR "External")
    set(CPACK_EXTERNAL_ENABLE_STAGING ON)
    set(CPACK_EXTERNAL_PACKAGE_SCRIPT "${CMAKE_SOURCE_DIR}/cmake/package/CPackArch.cmake")
else()
    message(STATUS "Arch packages skipped: bsdtar (libarchive) not found")
endif()

# Package bases: the library lib<name>, its headers lib<name>-dev
set(PACKAGE_LIB "lib${PACKAGE_LIB_TARGET}")
set(PACKAGE_DEV "${PACKAGE_LIB}-dev")

# Setup the channel name
if(LIBASMATIC_STABLE_RELEASE)
    set(CHANNEL "")
    set(MIRROR_CHANNEL "-pre")
else()
    set(CHANNEL "-pre")
    set(MIRROR_CHANNEL "")
endif()

# Edit release value (run count)
if(LIBASMATIC_STABLE_RELEASE)
    # A stable version should never have to be rebuild and should always be removed or marked as depreacted
    set(CPACK_RPM_PACKAGE_RELEASE "1")
    set(CPACK_DEBIAN_PACKAGE_RELEASE "1")
    set(CPACK_ARCH_PACKAGE_RELEASE "1")
elseif(DEFINED PACKAGE_RELEASE)
    set(CPACK_RPM_PACKAGE_RELEASE "${PACKAGE_RELEASE}")
    set(CPACK_DEBIAN_PACKAGE_RELEASE "${PACKAGE_RELEASE}")
    set(CPACK_ARCH_PACKAGE_RELEASE "${PACKAGE_RELEASE}")
else() # 0 is impossible for github.run_number
    set(CPACK_RPM_PACKAGE_RELEASE "0")
    set(CPACK_DEBIAN_PACKAGE_RELEASE "0")
    set(CPACK_ARCH_PACKAGE_RELEASE "0")
endif()

# Version constraint of the packages of the same build: exact for a pre-release, minimal for a stable one
if(LIBASMATIC_STABLE_RELEASE)
    set(RPM_SAME_VERSION ">= ${PROJECT_VERSION}")
    set(DEB_SAME_VERSION "(>= ${PROJECT_VERSION})")
    set(ARCH_SAME_VERSION ">=${PROJECT_VERSION}")
else()
    set(RPM_SAME_VERSION "= ${PROJECT_VERSION}-${CPACK_RPM_PACKAGE_RELEASE}")
    set(DEB_SAME_VERSION "(= ${PROJECT_VERSION}-${CPACK_DEBIAN_PACKAGE_RELEASE})")
    set(ARCH_SAME_VERSION "=${PROJECT_VERSION}-${CPACK_ARCH_PACKAGE_RELEASE}")
endif()

# Conflict between the stable & unstable channels of a package (the stable one obsoletes the -pre one)
macro(package_channel_conflict COMPONENT NAME)
    # COMPONENT: "" for the main package, else the component in upper case (LIB, HEADERS-DB...)
    if("${COMPONENT}" STREQUAL "")
        set(RPM_KEY "CPACK_RPM_PACKAGE")
        set(DEB_KEY "CPACK_DEBIAN_PACKAGE")
        set(ARCH_KEY "CPACK_ARCH_PACKAGE")
    else()
        set(RPM_KEY "CPACK_RPM_${COMPONENT}_PACKAGE")
        set(DEB_KEY "CPACK_DEBIAN_${COMPONENT}_PACKAGE")
        set(ARCH_KEY "CPACK_ARCH_${COMPONENT}_PACKAGE")
    endif()
    if(LIBASMATIC_STABLE_RELEASE)
        # If a recent stable version exist the <package>-pre installation will result in the stable version
        set(${RPM_KEY}_OBSOLETES "${NAME}${MIRROR_CHANNEL} <= ${PROJECT_VERSION}")
        set(${DEB_KEY}_REPLACES "${NAME}${MIRROR_CHANNEL} (<= ${PROJECT_VERSION})")
        set(${ARCH_KEY}_REPLACES "${NAME}${MIRROR_CHANNEL}<=${PROJECT_VERSION}")
    endif()
    set(${RPM_KEY}_CONFLICTS "${NAME}${MIRROR_CHANNEL}")
    set(${DEB_KEY}_BREAKS "${NAME}${MIRROR_CHANNEL}")
    set(${DEB_KEY}_CONFLICTS "${NAME}${MIRROR_CHANNEL}")
    set(${ARCH_KEY}_CONFLICTS "${NAME}${MIRROR_CHANNEL}")
endmacro()

# Separate the library & the headers
set(CPACK_RPM_COMPONENT_INSTALL ON)
set(CPACK_DEB_COMPONENT_INSTALL ON)
if(LIBASMATIC_PACKAGE)
    # Global package: installs the default packages (Optimized variant and headers)
    set(CPACK_PACKAGE_NAME "${PACKAGE_LIB}${CHANNEL}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Project libasmatic (global)")
    set(CPACK_COMPONENTS_ALL "")
    set(CPACK_COMPONENT_INCLUDE_TOPLEVEL_DIRECTORY OFF) # In case~
    package_channel_conflict("" "${PACKAGE_LIB}")
    set(CPACK_RPM_PACKAGE_REQUIRES "${PACKAGE_LIB}-op${CHANNEL} ${RPM_SAME_VERSION}")
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "${PACKAGE_LIB}-op${CHANNEL} ${DEB_SAME_VERSION}")
    set(CPACK_ARCH_PACKAGE_DEPENDS "${PACKAGE_LIB}-op${CHANNEL}${ARCH_SAME_VERSION}")
elseif(LIBASMATIC_DEV_PACKAGE)
    # Headers + CMake config (-dev), and the CMake config of each variant (-dev-db, -dev-as, -dev-op)
    set(CPACK_PACKAGE_NAME "${PACKAGE_DEV}${CHANNEL}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Project libasmatic (headers/cmake)")
    set(CPACK_COMPONENTS_ALL headers)
    set(CPACK_RPM_HEADERS_PACKAGE_NAME "${CPACK_PACKAGE_NAME}")
    set(CPACK_DEBIAN_HEADERS_PACKAGE_NAME "${CPACK_PACKAGE_NAME}")
    package_channel_conflict("" "${PACKAGE_DEV}")

    foreach(variant db as op)
        string(TOUPPER "${variant}" VARIANT_UPPER)
        list(APPEND CPACK_COMPONENTS_ALL headers-${variant})
        set(CPACK_RPM_HEADERS-${VARIANT_UPPER}_PACKAGE_NAME "${PACKAGE_DEV}-${variant}${CHANNEL}")
        set(CPACK_DEBIAN_HEADERS-${VARIANT_UPPER}_PACKAGE_NAME "${PACKAGE_DEV}-${variant}${CHANNEL}")
        set(CPACK_ARCH_HEADERS-${VARIANT_UPPER}_PACKAGE_NAME "${PACKAGE_DEV}-${variant}${CHANNEL}")
        package_channel_conflict("HEADERS-${VARIANT_UPPER}" "${PACKAGE_DEV}-${variant}")
    endforeach()
else()
    # One variant of the library: -db (Debug), -as (Asan), -op (Optimized, default)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(VARIANT "db")
        set(VARIANT_SUMMARY "debug")
    elseif(CMAKE_BUILD_TYPE STREQUAL "Asan")
        set(VARIANT "as")
        set(VARIANT_SUMMARY "asan")
    else()
        set(VARIANT "op")
        set(VARIANT_SUMMARY "optimized")
    endif()
    set(CPACK_PACKAGE_NAME "${PACKAGE_LIB}-${VARIANT}${CHANNEL}") # file name base: <base>-<variant>-<version>-<system>-<component>
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Project libasmatic (${VARIANT_SUMMARY})")

    # Library: libasmatic.a, libasmatic_debug.a, libasmatic_asan.a (installed side by side)
    set(CPACK_COMPONENTS_ALL lib)
    set(CPACK_RPM_LIB_PACKAGE_NAME "${PACKAGE_LIB}-${VARIANT}${CHANNEL}")
    set(CPACK_DEBIAN_LIB_PACKAGE_NAME "${PACKAGE_LIB}-${VARIANT}${CHANNEL}")
    set(CPACK_ARCH_LIB_PACKAGE_NAME "${PACKAGE_LIB}-${VARIANT}${CHANNEL}")
    package_channel_conflict("LIB" "${PACKAGE_LIB}-${VARIANT}")
    if(LIBASMATIC_PACKAGE_DEV)
        set(CPACK_RPM_LIB_PACKAGE_REQUIRES "${PACKAGE_DEV}${CHANNEL} ${RPM_SAME_VERSION}, ${PACKAGE_DEV}-${VARIANT}${CHANNEL} ${RPM_SAME_VERSION}")
        set(CPACK_DEBIAN_LIB_PACKAGE_DEPENDS "${PACKAGE_DEV}${CHANNEL} ${DEB_SAME_VERSION}, ${PACKAGE_DEV}-${VARIANT}${CHANNEL} ${DEB_SAME_VERSION}")
        set(CPACK_ARCH_LIB_PACKAGE_DEPENDS "${PACKAGE_DEV}${CHANNEL}${ARCH_SAME_VERSION}" "${PACKAGE_DEV}-${VARIANT}${CHANNEL}${ARCH_SAME_VERSION}")
    endif()
    if(VARIANT STREQUAL "db")
        set(CPACK_RPM_LIB_PACKAGE_SUGGESTS "gdb") # Suggests the installation of gdb along side the debug version
        set(CPACK_DEBIAN_LIB_PACKAGE_SUGGESTS "gdb")
        set(CPACK_ARCH_LIB_PACKAGE_OPTDEPENDS "gdb: debugging")
    endif()
endif()

# Arch (same names, channels and dependencies as the RPM / DEB, read by cmake/package/CPackArch.cmake)
set(CPACK_ARCH_PACKAGE_NAME ${CPACK_PACKAGE_NAME})
set(CPACK_ARCH_PACKAGE_DESCRIPTION "${CPACK_PACKAGE_DESCRIPTION_SUMMARY}")
set(CPACK_ARCH_PACKAGE_URL "https://github.com/TsukiNi22/libasmatic")
set(CPACK_ARCH_PACKAGE_PACKAGER "${CPACK_PACKAGE_VENDOR} <${CPACK_PACKAGE_CONTACT}>")
set(CPACK_ARCH_PACKAGE_LICENSE "MIT")
set(CPACK_ARCH_PACKAGE_ARCHITECTURE "any") # global package & headers
set(CPACK_ARCH_LIB_PACKAGE_ARCHITECTURE "${CMAKE_SYSTEM_PROCESSOR}")

# RPM
set(CPACK_RPM_PACKAGE_LICENSE "MIT")
set(CPACK_RPM_PACKAGE_ARCHITECTURE "x86_64") # NASM x86-64 only

# Debian
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "TsukiNi22")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "https://github.com/TsukiNi22/libasmatic")
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")

include(CPack)
