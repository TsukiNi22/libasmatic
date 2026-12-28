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
;**  27/12/2026 by Tsukini
;
;File Name:
;**  args.inc
;
;File Description:
;**  Values related to the program arguments given by the kernel:
;**  argc, argv, envp and auxv (AUXV_AT_*).
;**************************************************************;

%ifndef ASMATIC_SYSTEM_ARGS_INC
    %define ASMATIC_SYSTEM_ARGS_INC

; stack at the start of the program: argc | argv, NULL | envp, NULL | auxv, AUXV_AT_NULL
ARGS_ARGC_OFFSET equ 0 ; offset of argc
ARGS_ARGV_OFFSET equ 8 ; offset of argv
ARGS_COUNT       equ 4 ; argc, argv, envp, auxv

; limits (execve)
MAX_ARG_STRLEN  equ 131072     ; max size of one argument, the ending 0 included
MAX_ARG_STRINGS equ 0x7fffffff ; max number of arguments

; auxv entry (type, value)
AUXV_TYPE  equ 0  ; offset of the type (AUXV_AT_*)
AUXV_VALUE equ 8  ; offset of the value
AUXV_SIZE  equ 16 ; size of one entry

; auxv
AUXV_AT_NULL   equ 0 ; end of the auxv
AUXV_AT_IGNORE equ 1 ; entry to skip

; executable
AUXV_AT_EXECFD equ 2  ; file descriptor of the program
AUXV_AT_PHDR   equ 3  ; ptr to the program headers
AUXV_AT_PHENT  equ 4  ; size of one program header
AUXV_AT_PHNUM  equ 5  ; number of program headers
AUXV_AT_BASE   equ 7  ; address of ld.so (0 = static)
AUXV_AT_FLAGS  equ 8  ; flags (mostly 0)
AUXV_AT_ENTRY  equ 9  ; address of _start
AUXV_AT_NOTELF equ 10 ; true: not an ELF
AUXV_AT_EXECFN equ 31 ; path given to execve

; user
AUXV_AT_UID    equ 11 ; real user id
AUXV_AT_EUID   equ 12 ; effective user id
AUXV_AT_GID    equ 13 ; real group id
AUXV_AT_EGID   equ 14 ; effective group id
AUXV_AT_SECURE equ 23 ; true: setuid like program, don't trust the environ

; cpu
AUXV_AT_PLATFORM      equ 15 ; name of the platform ("x86_64")
AUXV_AT_HWCAP         equ 16 ; cpu features
AUXV_AT_BASE_PLATFORM equ 24 ; name of the real platform (not on x86-64)
AUXV_AT_HWCAP2        equ 26 ; more cpu features
AUXV_AT_HWCAP3        equ 29 ; not on x86-64
AUXV_AT_HWCAP4        equ 30 ; not on x86-64

; system
AUXV_AT_PAGESZ            equ 6  ; size of a memory page
AUXV_AT_CLKTCK            equ 17 ; clock ticks per second
AUXV_AT_RANDOM            equ 25 ; ptr to 16 random bytes (stack canary)
AUXV_AT_RSEQ_FEATURE_SIZE equ 27 ; size of the rseq area
AUXV_AT_RSEQ_ALIGN        equ 28 ; alignment of the rseq area
AUXV_AT_SYSINFO_EHDR      equ 33 ; ptr to the vDSO
AUXV_AT_MINSIGSTKSZ       equ 51 ; min size of a signal stack

%endif ; ASMATIC_SYSTEM_ARGS_INC
