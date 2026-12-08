/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 08/12/2026 by @author Tsukini

File Name:
##  @file asmatic.h

File Description:
##  Public C API of libasmatic (NASM x86-64, System V ABI),
##  usable from C and C++
\**************************************************************/

#ifndef ASMATIC_H
    #define ASMATIC_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <stddef.h> // size_t

    #ifdef __cplusplus
        extern "C" {
    #endif

//----------------------------------------------------------------//
/* PROTOTYPE */

/* string */
size_t asm_strlen(const char* str); // Length of str, 0 when str is NULL

#ifdef __cplusplus
    }
#endif

#endif /* ASMATIC_H */
