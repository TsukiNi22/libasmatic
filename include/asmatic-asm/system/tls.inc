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
;**  tls.inc
;
;File Description:
;**  Values related to the thread local storage (TLS).
;**************************************************************;

%ifndef ASMATIC_SYSTEM_TLS_INC
    %define ASMATIC_SYSTEM_TLS_INC

; arch_prctl codes
ARCH_SET_GS equ 0x1001 ; set the gs base
ARCH_SET_FS equ 0x1002 ; set the fs base (thread pointer)
ARCH_GET_FS equ 0x1003 ; get the fs base
ARCH_GET_GS equ 0x1004 ; get the gs base

%endif ; ASMATIC_SYSTEM_TLS_INC
