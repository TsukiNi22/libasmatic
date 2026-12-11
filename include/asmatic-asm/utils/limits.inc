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
;**  Limits of the integer types (same names as <stdint.h>):
;**  INTn_MIN / INTn_MAX / UINTn_MAX for n = 8, 16, 32, 64.
;**************************************************************;

%ifndef ASMATIC_UTILS_LIMITS_INC
    %define ASMATIC_UTILS_LIMITS_INC

; 8 bits
INT8_MIN  equ -0x80 ; -128
INT8_MAX  equ 0x7F  ; 127
UINT8_MAX equ 0xFF  ; 255

; 16 bits
INT16_MIN  equ -0x8000 ; -32 768
INT16_MAX  equ 0x7FFF  ; 32 767
UINT16_MAX equ 0xFFFF  ; 65 535

; 32 bits
INT32_MIN  equ -0x80000000 ; -2 147 483 648
INT32_MAX  equ 0x7FFFFFFF  ; 2 147 483 647
UINT32_MAX equ 0xFFFFFFFF  ; 4 294 967 295

; 64 bits
INT64_MIN  equ -0x7FFFFFFFFFFFFFFF - 1 ; -9 223 372 036 854 775 808 (written -MAX - 1: 0x8000000000000000 doesn't fit a signed 64 bits)
INT64_MAX  equ 0x7FFFFFFFFFFFFFFF      ; 9 223 372 036 854 775 807
UINT64_MAX equ 0xFFFFFFFFFFFFFFFF      ; 18 446 744 073 709 551 615 (all bits at 1, same bits as -1)

%endif ; ASMATIC_UTILS_LIMITS_INC
