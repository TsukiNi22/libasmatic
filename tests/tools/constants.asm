;**************************************************************;
;
; ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
; ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
;  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
;  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
; ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
; ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝
;
;Edition:
;**  26/12/2026 by Tsukini
;
;File Name:
;**  constants.asm
;
;File Description:
;**  Every constant of the .inc files (except exception/exception.inc) exported as
;**  a qword tests_inc_<NAME>, read by the unit tests (tests/inc/constants.cpp).
;**  The enum macros of utils/enum.inc are exported the same way.
;**************************************************************;

; xstyle: ignore-file ASM-SYMBOL-DECL (tests_inc_<NAME> labels made by the export macro)

%include "exception/define.inc"
%include "exception/fatal.inc"
%include "system/call.inc"
%include "system/define.inc"
%include "system/limits.inc"
%include "utils/ascii.inc"
%include "utils/define.inc"
%include "utils/enum.inc"
%include "utils/limits.inc"

; exported a second time: the include guards must skip them
%include "utils/ascii.inc"
%include "utils/define.inc"
%include "utils/limits.inc"

; enum of the tests: auto increment, forced value, continue after the forced value
enum_new tests
enum tests, TESTS_ENUM_A
enum tests, TESTS_ENUM_B
enum tests, TESTS_ENUM_C, 10
enum tests, TESTS_ENUM_D

; one qword per constant: tests_inc_<NAME>
%macro export 1-*
    %rep %0
        global tests_inc_%1:data QWORD_SIZE
        tests_inc_%1: dq %1
        %rotate 1
    %endrep
%endmacro

section .rodata
    ; exception/define.inc
    export OK, KO

    ; exception/fatal.inc
    export FATAL_RAW, FATAL_BAD_CODE, FATAL_PANIC, FATAL_STACK_SMASH, FATAL_TLS, FATAL_NESTED, FATAL_ASSERT, FATAL_UNREACHABLE

    ; system/call.inc
    export SYS_READ, SYS_WRITE, SYS_OPEN, SYS_CLOSE, SYS_LSEEK, SYS_PIPE, SYS_DUP, SYS_DUP2
    export SYS_GETCWD, SYS_CHDIR, SYS_MKDIR, SYS_UNLINK
    export SYS_MMAP, SYS_MPROTECT, SYS_MUNMAP, SYS_BRK
    export SYS_GETPID, SYS_FORK, SYS_EXECVE, SYS_EXIT, SYS_EXIT_GROUP, SYS_WAIT4, SYS_KILL
    export SYS_NANOSLEEP, SYS_CLOCK_GETTIME, SYS_GETRANDOM

    ; system/define.inc
    export PAGE_SIZE, STACK_ALIGN, STACK_SLOT_SIZE, STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO

    ; system/limits.inc
    export PATH_MAX, NAME_MAX, PIPE_BUF, IOV_MAX, REG_ARGS_MAX

    ; utils/define.inc
    export BYTE_SIZE, WORD_SIZE, DWORD_SIZE, QWORD_SIZE, PTR_SIZE
    export INT8_SIGN_BIT, INT16_SIGN_BIT, INT32_SIGN_BIT, INT64_SIGN_BIT
    export LOW8_MASK, HIGH8_MASK, LOW16_MASK, HIGH16_MASK, LOW32_MASK, HIGH32_MASK
    export null, NULL, false, true, FALSE, TRUE

    ; utils/ascii.inc
    export eof, EOF
    export ASCII_NULL, ASCII_SOH, ASCII_STX, ASCII_ETX, ASCII_EOT, ASCII_ENQ, ASCII_ACK, ASCII_BEL
    export ASCII_BS, ASCII_HT, ASCII_LF, ASCII_VT, ASCII_FF, ASCII_CR, ASCII_SO, ASCII_SI
    export ASCII_DLE, ASCII_DC1, ASCII_DC2, ASCII_DC3, ASCII_DC4, ASCII_NAK, ASCII_SYN, ASCII_ETB
    export ASCII_CAN, ASCII_EM, ASCII_SUB, ASCII_ESC, ASCII_FS, ASCII_GS, ASCII_RS, ASCII_US, ASCII_DEL

    ; utils/limits.inc
    export INT8_MIN, INT8_MAX, UINT8_MAX, INT16_MIN, INT16_MAX, UINT16_MAX
    export INT32_MIN, INT32_MAX, UINT32_MAX, INT64_MIN, INT64_MAX, UINT64_MAX

    ; utils/enum.inc
    export TESTS_ENUM_A, TESTS_ENUM_B, TESTS_ENUM_C, TESTS_ENUM_D

section .note.GNU-stack noalloc noexec nowrite progbits
