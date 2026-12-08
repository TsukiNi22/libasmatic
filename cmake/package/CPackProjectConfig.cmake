#**************************************************************#
#Edition:
#**  08/12/2026 by Tsukini
#
#File Name:
#**  CPackProjectConfig.cmake
#
#File Description:
#**  Read by CPack for each generator: install prefix of the
#**  Arch packages (External generator)
#**************************************************************#

if(CPACK_GENERATOR STREQUAL "External")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr") # Arch packages (default: the root)
endif()
