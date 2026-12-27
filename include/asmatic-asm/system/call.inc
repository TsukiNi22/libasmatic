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
;**  call.inc
;
;File Description:
;**  Linux x86-64 system call numbers (SYS_*) the library uses.
;**************************************************************;

%ifndef ASMATIC_SYSTEM_CALL_INC
    %define ASMATIC_SYSTEM_CALL_INC

; syscall main value (Linux x86-64)

; file
SYS_READ  equ 0
SYS_WRITE equ 1
SYS_OPEN  equ 2
SYS_CLOSE equ 3
SYS_LSEEK equ 8
SYS_PIPE  equ 22
SYS_DUP   equ 32
SYS_DUP2  equ 33

; filesystem
SYS_GETCWD equ 79
SYS_CHDIR  equ 80
SYS_MKDIR  equ 83
SYS_UNLINK equ 87

; memory
SYS_MMAP     equ 9
SYS_MPROTECT equ 10
SYS_MUNMAP   equ 11
SYS_BRK      equ 12

; process
SYS_GETPID     equ 39
SYS_FORK       equ 57
SYS_EXECVE     equ 59
SYS_EXIT       equ 60  ; actual thread only
SYS_EXIT_GROUP equ 231 ; whole process
SYS_WAIT4      equ 61
SYS_KILL       equ 62
SYS_ARCH_PRCTL equ 158 ; fs / gs base (ARCH_* in system/tls.inc)

; time
SYS_NANOSLEEP     equ 35
SYS_CLOCK_GETTIME equ 228

; other
SYS_GETRANDOM equ 318

%endif ; ASMATIC_SYSTEM_CALL_INC
