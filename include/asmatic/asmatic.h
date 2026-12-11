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
##  @file asmatic.h

File Description:
##  Main include for every part of the libasmatic (C & C++ compatible)
##  Sections selected with a define before the include (_AsmString, _AsmArray, _AsmStart),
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
 * Section names start with _Asm: _String / _Array are template parameters of the std (a define with that name breaks <string>)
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
#if !defined(_AsmString) && !defined(_AsmArray) && !defined(_AsmStart) && !defined(_Asmatic)
    #define _Asmatic
#endif

/* Activate all the sections */ // (_Asmatic = every section)
#ifdef _Asmatic
    #define _AsmString
    #define _AsmArray
    #define _AsmStart
#endif

//----------------------------------------------------------------//
/* INCLUDE */

/* Common macros (extern "C", return codes) */
#include "define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW, ASMATIC_NORETURN, ASMATIC_OK, ASMATIC_KO, OK, KO

/* String */
#ifdef _AsmString
    // -> Length of a NULL-terminated string
    #include "string/len.h" // strlen
#endif

/* Array */
#ifdef _AsmArray
    // -> Length of an array ended by a zero item, call of an array of functions (init / fini arrays), in order or reversed
    #include "array/call2.h" // call_array2_, call_rarray2_ (asm only)
    #include "array/call.h"  // call_array, call_rarray, call_array_, call_rarray_
    #include "array/len.h"   // arraylen
#endif

/* Start */
#ifdef _AsmStart
    // -> Exit points and globals of _start (the environment, the auxiliary vector...)
    #include "start.h" // exit, exit0, exit1, exit2, _argc, _argv, environ, auxv
#endif
