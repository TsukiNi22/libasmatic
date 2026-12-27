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
##  @file start.h

File Description:
##  Prototypes of the start section: controlled exit points, stack canary failure and globals set by _start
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

/* controlled exit points of _start (labels inside _start, never return: the next steps of _start run from the stack of the caller) */
/* exit, exit0, exit1, exit2: panic (message on stderr, exit code FATAL_PANIC) when the step they jump to has already started (ex: exit called from an atexit function) */
/* exit code: only the low byte is kept (code & 0xff), the one of main / exit, 0 before main */
void exit(int code) ASMATIC_NOTHROW ASMATIC_NORETURN; // keeps code as the exit code, then the atexit functions, the fini array (last to first) and exit_group
void exit0(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps before the init array: init, main, atexit, fini, exit_group (preinit skipped)
void exit1(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps before main: main, atexit, fini, exit_group (preinit & init skipped)
void exit2(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps after the atexit functions: the fini array, then exit_group with the current exit code (atexit skipped)
void exit3(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // jumps to exit_group with the current exit code (atexit & fini skipped)
void _exit(int code) ASMATIC_NORETURN; // exit_group at once (atexit & fini skipped), like exit3 but with code as the exit code; no noexcept: same declaration as <unistd.h>

/* functions run at the exit (main returned or exit called), before the fini array, last registered first */
int atexit(void (*function)(void)) ASMATIC_NOTHROW; // registers function (32 at most): ASMATIC_OK, ASMATIC_KO when NULL or full, panic when the atexit functions have already started

/* stack canary (-fstack-protector*): called when the canary of a function changed, never return (message on stderr, exit code FATAL_STACK_SMASH, atexit & fini skipped) */
void __stack_chk_fail(void) ASMATIC_NOTHROW ASMATIC_NORETURN; // name fixed by the ABI, called by the code gcc / clang add
void stack_smashed(void) ASMATIC_NOTHROW ASMATIC_NORETURN;    // same function, clearer name for a direct call

/* globals written by _start before the init arrays */
extern long _argc;           // number of arguments
extern char** _argv;         // arguments, ended by NULL
extern char** _environ;      // environment, ended by NULL
extern unsigned long* _auxv; // ELF auxiliary vector: pairs (type, value), ended by AT_NULL (<elf.h>)

ASMATIC_END_C

#endif /* ASMATIC_START_H */
