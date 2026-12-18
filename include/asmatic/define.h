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
##  @file define.h

File Description:
##  Macros shared by every header: C linkage, noexcept, noreturn, return codes
\**************************************************************/

#ifndef ASMATIC_DEFINE_H
    #define ASMATIC_DEFINE_H

    //----------------------------------------------------------------//
    /* DEFINE */

    /* C linkage (the functions are written in NASM, no name mangling) */
    #ifdef __cplusplus
        #define ASMATIC_BEGIN_C extern "C" { // open the C linkage block
        #define ASMATIC_END_C   }            // close the C linkage block
        #define ASMATIC_NOTHROW noexcept     // same specifier as the libc declaration of strlen & co (else: conflicting declaration)
    #else
        #define ASMATIC_BEGIN_C              // nothing in C
        #define ASMATIC_END_C                // nothing in C
        #define ASMATIC_NOTHROW              // nothing in C
    #endif

    /* function that never returns (exit & co) */
    #define ASMATIC_NORETURN __attribute__((noreturn))

    /* thread local variable (one copy per thread: the exception status) */
    #ifdef __cplusplus
        #define ASMATIC_THREAD_LOCAL thread_local // C++11
    #else
        #define ASMATIC_THREAD_LOCAL _Thread_local // C11
    #endif

    /* return codes (same values as asmatic-asm/exception/define.inc) */
    #define ASMATIC_OK 0    // success
    #define ASMATIC_KO (-1) // error, should always be at -1 (a promise)
    #ifndef OK
        #define OK ASMATIC_OK // short name (only if free)
    #endif
    #ifndef KO
        #define KO ASMATIC_KO // short name (only if free)
    #endif

#endif /* ASMATIC_DEFINE_H */
