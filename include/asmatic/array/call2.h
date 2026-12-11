/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  11/12/2026 by Tsukini

File Name:
##  @file call2.h

File Description:
##  call_array2_ / call_rarray2_: call_array_ / call_rarray_ with arguments,
##  the n arguments are taken from the caller stack (src/asmatic/array/call2.asm)
\**************************************************************/

#ifndef ASMATIC_ARRAY_CALL2_H
    #define ASMATIC_ARRAY_CALL2_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <stddef.h> // size_t
    #include <stdint.h> // int64_t

    /* common */
    #include "../define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* range [start, end) with arguments (used by _start, asm only: not callable from C, no nothrow: the called functions may throw) */
int64_t call_array2_(void (*const *start)(void), void (*const *end)(void), size_t n);  // same as call_array_, each call gets the n arguments pushed on the stack before the call (rdi ... r9, then the stack)
int64_t call_rarray2_(void (*const *start)(void), void (*const *end)(void), size_t n); // same as call_array2_, end[-1] to start[0]

ASMATIC_END_C

#endif /* ASMATIC_ARRAY_CALL2_H */
