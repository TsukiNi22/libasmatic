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
##  @file call.h

File Description:
##  call_array / call_rarray (+ the range versions call_array_ / call_rarray_):
##  call every function of an array of function pointers, first to last or
##  last to first (the init / fini arrays of the ELF, src/asmatic/array/call.asm)
\**************************************************************/

#ifndef ASMATIC_ARRAY_CALL_H
    #define ASMATIC_ARRAY_CALL_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* type */
    #include <stdint.h> // int64_t

    /* common */
    #include "../define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* array of function ended by NULL (no nothrow: the called functions may throw) */
int64_t call_array(void (*const *array)(void));  // calls array[0] ... until the NULL item, returns OK | Error: array == NULL, returns KO
int64_t call_rarray(void (*const *array)(void)); // same as call_array, last item to first

/* range [start, end) (used by _start for the init / fini arrays) */
int64_t call_array_(void (*const *start)(void), void (*const *end)(void));  // calls start[0] ... end[-1], nothing if start == end, returns OK | Error: start or end == NULL, returns KO
int64_t call_rarray_(void (*const *start)(void), void (*const *end)(void)); // same as call_array_, end[-1] to start[0]

ASMATIC_END_C

#endif /* ASMATIC_ARRAY_CALL_H */
