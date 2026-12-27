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
;**  canary.inc
;
;File Description:
;**  Macros related to the stack canary (buffer overflow detection).
;**************************************************************;

%ifndef ASMATIC_SYSTEM_CANARY_INC
    %define ASMATIC_SYSTEM_CANARY_INC

CANARY_OFFSET equ 0x28 ; offset of the canary in fs (ABI)

; store the canary in the stack (before anything related to the stack)
%macro _canary_init 0
    push qword [fs:CANARY_OFFSET]
%endmacro

; check the canary (just before a ret and after the stack was restored), use r11
%macro _canary_fini 0
    pop r11 ; get back the canary
    sub r11, [fs:CANARY_OFFSET] ; 0 = not modified (since a - a = 0 and r11 should be equal to the canary)
    jnz stack_smashed
%endmacro

%endif ; ASMATIC_SYSTEM_CANARY_INC
