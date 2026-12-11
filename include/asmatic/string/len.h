/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  10/12/2026 by Tsukini

File Name:
##  @file len.h

File Description:
##  strlen: length of a NULL-terminated string (src/asmatic/string/len.asm)
\**************************************************************/

#ifndef ASMATIC_STRING_LEN_H
    #define ASMATIC_STRING_LEN_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <stddef.h> // size_t

    /* common */
    #include "../define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* string */
size_t strlen(const char *str) ASMATIC_NOTHROW; // Error: str == NULL, returns (size_t) KO (SIZE_MAX)

ASMATIC_END_C

#endif /* ASMATIC_STRING_LEN_H */
