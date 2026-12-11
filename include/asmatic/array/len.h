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
##  arraylen: number of items of an array ended by an all-zero item (src/asmatic/array/len.asm)
\**************************************************************/

#ifndef ASMATIC_ARRAY_LEN_H
    #define ASMATIC_ARRAY_LEN_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <stddef.h> // size_t
    #include <stdint.h> // int64_t

    /* common */
    #include "../define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* array */
int64_t arraylen(const void *array, size_t item_size) ASMATIC_NOTHROW; // Error: array == NULL or item_size == 0, returns KO

ASMATIC_END_C

#endif /* ASMATIC_ARRAY_LEN_H */
