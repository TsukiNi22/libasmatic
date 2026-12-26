/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  26/12/2026 by Tsukini

File Name:
##  @file fatal.h

File Description:
##  Prototypes of the fatal section: end the whole program (exit_group) with an optional message
##  and a FATAL_* exit code, without the exception handler (src/asmatic/exception/fatal.asm)
\**************************************************************/

// xstyle: ignore-file CPP-TYPEDEF,CPP-CLASS-NAME (C header: typedef and snake_case types, readable from C and C++)

#ifndef ASMATIC_EXCEPTION_FATAL_H
    #define ASMATIC_EXCEPTION_FATAL_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* common */
    #include "../define.h" // ASMATIC_BEGIN_C, ASMATIC_END_C, ASMATIC_NOTHROW, ASMATIC_NORETURN

//----------------------------------------------------------------//
/* TYPEDEF */

/* exit codes of fatal / panic (same values as asmatic-asm/exception/fatal.inc), the message is written on stderr before the exit */
typedef enum fatal_code_e {
    FATAL_RAW = 1,     // no particular reason: only the message explains it (NULL: "no information given")
    FATAL_BAD_CODE,    // invalid code given to the fatal call
    FATAL_PANIC,       // panic(message) called by the program or the library
    FATAL_STACK_SMASH, // __stack_chk_fail: a canary changed, the stack is corrupted
    FATAL_TLS,         // TLS setup failed: no thread pointer, so no exception (it is a tls variable)
    FATAL_NESTED,      // exception raised while one is being handled (the handler failed)
    FATAL_ASSERT,      // assertion failed (future assert macro: a bug, not an error)
    FATAL_UNREACHABLE, // code that must never run was reached (after exit_group, ...)
} fatal_code_t;

//----------------------------------------------------------------//
/* PROTOTYPE */

ASMATIC_BEGIN_C

/* end the whole program at once: no atexit function, no fini array (the state of the program can't be trusted any more) */
void panic(const char* message) ASMATIC_NOTHROW ASMATIC_NORETURN;              // fatal(message, FATAL_PANIC)
void fatal(const char* message, int code) ASMATIC_NOTHROW ASMATIC_NORETURN;    // writes message on stderr (NULL: default message), then exit_group(code), FATAL_BAD_CODE when code is not a fatal_code_t
void terminate(int code) ASMATIC_NOTHROW ASMATIC_NORETURN;                     // exit_group(code) without any message (only the low byte is kept: code & 0xff)

ASMATIC_END_C

#endif /* ASMATIC_EXCEPTION_FATAL_H */
