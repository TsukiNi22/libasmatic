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
;**  define.inc
;
;File Description:
;**  Linux x86-64 values that are not limits: native size, page size, stack
;**  alignment of the System V ABI and the standard file descriptors.
;**************************************************************;

%ifndef ASMATIC_SYSTEM_DEFINE_INC
    %define ASMATIC_SYSTEM_DEFINE_INC

; cpu
;   %define, not equ: NASM silently ignores an equ in "section ... align=" (alignment of 1)
%define NATIVE_SIZE 8 ; native size of the system (64 bits): biggest data read in one access by a general register, alignment of the sections

; memory
PAGE_SIZE equ 4096 ; size of a memory page (mmap / mprotect / munmap work on whole pages)
STACK_ALIGN equ 16 ; rsp must be a multiple of it before a call (and rsp, -STACK_ALIGN aligns it)
STACK_SLOT_SIZE equ 8 ; size of one stack slot (push / pop / call return address, argument on the stack)

; standard file descriptors
STDIN_FILENO  equ 0
STDOUT_FILENO equ 1
STDERR_FILENO equ 2

%endif ; ASMATIC_SYSTEM_DEFINE_INC
