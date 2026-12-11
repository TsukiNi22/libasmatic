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
;**  11/12/2026 by Tsukini
;
;File Name:
;**  limits.inc
;
;File Description:
;**  Limits of the Linux system (same names as <limits.h>): path and
;**  file name lengths, atomic pipe write, number of iovec of readv / writev.
;**************************************************************;

%ifndef ASMATIC_SYSTEM_LIMITS_INC
    %define ASMATIC_SYSTEM_LIMITS_INC

; file system
PATH_MAX equ 4096 ; max length of a path, the ending 0 included (getcwd / open / chdir / mkdir)
NAME_MAX equ 255  ; max length of a file name, the ending 0 not included

; input / output
PIPE_BUF equ 4096 ; a write of up to PIPE_BUF bytes in a pipe is atomic (never mixed with another write)
IOV_MAX  equ 1024 ; max number of iovec given to readv / writev

; calling convention (System V x86-64)
REG_ARGS_MAX equ 6 ; integer / pointer arguments passed in rdi, rsi, rdx, rcx, r8, r9, the next ones go on the stack

%endif ; ASMATIC_SYSTEM_LIMITS_INC
