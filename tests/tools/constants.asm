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
;**  28/12/2026 by Tsukini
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
; xstyle: ignore-file ASM-DATA-NAME (tests_inc_<NAME> keeps the name of the constant)

%include "exception/define.inc"
%include "exception/fatal.inc"
%include "system/args.inc"
%include "system/call.inc"
%include "system/canary.inc"
%include "system/define.inc"
%include "system/elf.inc"
%include "system/limits.inc"
%include "system/tls.inc"
%include "utils/ascii.inc"
%include "utils/constant.inc"
%include "utils/define.inc"
%include "utils/enum.inc"
%include "utils/limits.inc"

; exported a second time: the include guards must skip them
%include "system/args.inc"
%include "system/canary.inc"
%include "system/elf.inc"
%include "system/tls.inc"
%include "utils/ascii.inc"
%include "utils/constant.inc"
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

    ; system/args.inc
    export ARGS_ARGC_OFFSET, ARGS_ARGV_OFFSET, ARGS_COUNT, MAX_ARG_STRLEN, MAX_ARG_STRINGS
    export AUXV_TYPE, AUXV_VALUE, AUXV_SIZE
    export AUXV_AT_NULL, AUXV_AT_IGNORE, AUXV_AT_EXECFD, AUXV_AT_PHDR, AUXV_AT_PHENT, AUXV_AT_PHNUM
    export AUXV_AT_BASE, AUXV_AT_FLAGS, AUXV_AT_ENTRY, AUXV_AT_NOTELF, AUXV_AT_EXECFN
    export AUXV_AT_UID, AUXV_AT_EUID, AUXV_AT_GID, AUXV_AT_EGID, AUXV_AT_SECURE
    export AUXV_AT_PLATFORM, AUXV_AT_HWCAP, AUXV_AT_BASE_PLATFORM, AUXV_AT_HWCAP2, AUXV_AT_HWCAP3, AUXV_AT_HWCAP4
    export AUXV_AT_PAGESZ, AUXV_AT_CLKTCK, AUXV_AT_RANDOM, AUXV_AT_RSEQ_FEATURE_SIZE
    export AUXV_AT_RSEQ_ALIGN, AUXV_AT_SYSINFO_EHDR, AUXV_AT_MINSIGSTKSZ

    ; system/call.inc
    export SYS_READ, SYS_WRITE, SYS_OPEN, SYS_CLOSE, SYS_LSEEK, SYS_PIPE, SYS_DUP, SYS_DUP2
    export SYS_GETCWD, SYS_CHDIR, SYS_MKDIR, SYS_UNLINK
    export SYS_MMAP, SYS_MPROTECT, SYS_MUNMAP, SYS_BRK
    export SYS_GETPID, SYS_FORK, SYS_EXECVE, SYS_EXIT, SYS_EXIT_GROUP, SYS_WAIT4, SYS_KILL, SYS_ARCH_PRCTL
    export SYS_NANOSLEEP, SYS_CLOCK_GETTIME, SYS_GETRANDOM

    ; system/canary.inc
    export CANARY_OFFSET

    ; system/define.inc
    global tests_inc_NATIVE_SIZE:data QWORD_SIZE
    tests_inc_NATIVE_SIZE: dq NATIVE_SIZE ; a %define: export would name it tests_inc_8
    export PAGE_SIZE, STACK_ALIGN, STACK_SLOT_SIZE, STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO

    ; system/elf.inc
    export EHDR_OFFSET_TYPE, EHDR_OFFSET_ENTRY, EHDR_OFFSET_PHOFF, EHDR_OFFSET_PHNUM, EHDR_ET_DYN
    export PHDR_PT_INTERP, PHDR_PT_TLS, PHDR_SIZE, PHDR_OFFSET_VADDR, PHDR_OFFSET_FILESZ, PHDR_OFFSET_MEMSZ, PHDR_OFFSET_ALIGN
    export DYN_SIZE, DYN_OFFSET_TAG, DYN_OFFSET_VALUE, DYN_DT_NULL, DYN_DT_RELA, DYN_DT_RELASZ
    export RELA_SIZE, RELA_OFFSET_WHERE, RELA_OFFSET_TYPE, RELA_OFFSET_ADDEND, RELA_RELATIVE

    ; system/limits.inc
    export PATH_MAX, NAME_MAX, PIPE_BUF, IOV_MAX, REG_ARGS_MAX

    ; system/tls.inc
    export ARCH_SET_GS, ARCH_SET_FS, ARCH_GET_FS, ARCH_GET_GS
    global tests_inc_TLS_ALIGN:data QWORD_SIZE
    tests_inc_TLS_ALIGN: dq TLS_ALIGN ; a %define: export would name it tests_inc_64
    export TLS_SIZE, TCB_SIZE, TCB_SELF, TCB_CANARY

    ; utils/constant.inc
    export GOLDEN_RATIO64

    ; utils/define.inc
    export BYTE_SIZE, WORD_SIZE, DWORD_SIZE, QWORD_SIZE, PTR_SIZE, REG_SIZE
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

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
