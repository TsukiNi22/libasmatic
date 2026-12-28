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
;**  tls.inc
;
;File Description:
;**  Values related to the thread local storage (TLS).
;**************************************************************;

%ifndef ASMATIC_SYSTEM_TLS_INC
    %define ASMATIC_SYSTEM_TLS_INC

%include "system/define.inc"
%include "system/elf.inc"

; arch_prctl codes
ARCH_SET_GS equ 0x1001 ; set the gs base
ARCH_SET_FS equ 0x1002 ; set the fs base (thread pointer)
ARCH_GET_FS equ 0x1003 ; get the fs base
ARCH_GET_GS equ 0x1004 ; get the gs base

; %define, not equ: NASM silently ignores an equ in "section ... align=" (alignment of 1)
%define TLS_ALIGN 64 ; alignment of the block (max for a tls variable)
TLS_SIZE equ PAGE_SIZE ; size of the block, tcb included (multiple of TLS_ALIGN)

; thread control block (tcb)
TCB_SIZE   equ 64   ; size of the tcb
TCB_SELF   equ 0    ; offset of the ptr to the tcb itself (ABI)
TCB_CANARY equ 0x28 ; offset of the canary (ABI)

%endif ; ASMATIC_SYSTEM_TLS_INC
