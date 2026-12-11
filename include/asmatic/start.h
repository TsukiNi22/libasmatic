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
##  @file start.h

File Description:
##  Prototypes of the start section: controlled exit points and globals set by _start
##  (src/asmatic/start.asm)
\**************************************************************/

#ifndef ASMATIC_START_H
    #define ASMATIC_START_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* common */
    #include "define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW, ASMATIC_NORETURN

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* controlled exit points of _start (labels inside _start: they use its stack, the exit value is in rax) */
void exit(int code) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps after main: fini array, then exit_group(rax) (code not read: same type as the libc one, else conflicting types)
void exit0(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps before the init array (preinit skipped)
void exit1(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps before main (preinit & init skipped)
void exit2(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps after the fini array: exit_group(rdi)

/* globals written by _start before the init arrays */
extern long _argc;           // number of arguments
extern char** _argv;         // arguments, ended by NULL
extern char** environ;       // environment, ended by NULL
extern unsigned long* auxv;  // ELF auxiliary vector: pairs (type, value), ended by AT_NULL

ASMATIC_END_C

#endif /* ASMATIC_START_H */
