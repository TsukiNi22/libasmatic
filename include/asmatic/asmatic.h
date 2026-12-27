/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  27/12/2026 by Tsukini

File Name:
##  @file asmatic.h

File Description:
##  Main include for every part of the libasmatic (C & C++ compatible)
##  Sections selected with a define before the include (_Start, _String, _Array, _Exception),
##  nothing defined: everything is included
\**************************************************************/

// xstyle: ignore-file CPP-GUARD-MISSING (no guard on purpose: each include adds the sections defined before it)

//----------------------------------------------------------------//
/* INCLUDE */

/* Compiler check (__has_include: C23 or GCC / Clang extension) */
#ifndef __has_include
    #warning "libasmatic: __has_include is not supported (C23 or GCC / Clang extension), the include checks and fallbacks of libasmatic are disabled"
    #define __has_include(path) 1 // always true: every include is attempted, a missing one stops on the compiler error
#endif

/*
 * _String and _Array are also names of libstdc++ (<string>, <valarray>...): the section defines are removed at the end of this header,
 * the standard headers included after it still compile (a section define written before a standard header still breaks it)
*/

// Only if the redirection from ../asmatic.h was skipped
#ifndef __LIBASMATIC_VERSION__
    // Definition of the library version (imported or fallback)
    #if __has_include("version.h")
        #include "version.h" // __LIBASMATIC_VERSION__, asmatic_version
    #else
        #warning "libasmatic(__LIBASMATIC_VERSION__): asmatic/version.h not found, using fallback value"
        #define __LIBASMATIC_VERSION__ "[unknown]" // (fallback)
    #endif
#endif

//----------------------------------------------------------------//
/* DEFINE */

/* default: if nothing is defined - include everything */ // (a section = one define)
#if !defined(_Start) && !defined(_String) && !defined(_Array) && !defined(_Exception) && !defined(_Asmatic)
    #define _Asmatic
#endif

/* Activate all the sections */ // (_Asmatic = every section)
#ifdef _Asmatic
    #define _Start
    #define _String
    #define _Array
    #define _Exception
#endif

//----------------------------------------------------------------//
/* INCLUDE */

/* Common macros (extern "C", return codes) */
#include "define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW, ASMATIC_NORETURN, ASMATIC_OK, ASMATIC_KO, OK, KO

/* Start */
#ifdef _Start
    // -> Exit points, stack canary failure and globals of _start (the environment, the auxiliary vector...)
    #include "start.h" // exit, exit0, exit1, exit2, exit3, _exit, atexit, stack_smashed, __stack_chk_fail, _argc, _argv, _environ, _auxv
#endif

/* String */
#ifdef _String
    // -> Length of a NULL-terminated string
    #include "string/len.h" // strlen
#endif

/* Array */
#ifdef _Array
    // -> Length of an array ended by a zero item, call of an array of functions (init / fini arrays), in order or reversed
    #include "array/call2.h" // call_array2_, call_rarray2_ (asm only)
    #include "array/call.h"  // call_array, call_rarray, call_array_, call_rarray_
    #include "array/len.h"   // arraylen
#endif

/* Exception */
#ifdef _Exception
    // -> End of the program without the exception handler (message on stderr, FATAL_* exit code)
    #include "exception/fatal.h" // panic, fatal, terminate, fatal_code_t (FATAL_*)
#endif

//----------------------------------------------------------------//
/* UNDEF */

/* The section defines stop here: _String and _Array are also names of libstdc++ (<string>, <iostream>, <valarray>...) */
#undef _Start
#undef _String
#undef _Array
#undef _Exception
#undef _Asmatic
