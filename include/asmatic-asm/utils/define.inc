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
;**  Generic values that are not limits: sizes of the types in bytes,
;**  sign bit and low / high masks of the integer types, NULL, TRUE / FALSE.
;**************************************************************;

%ifndef ASMATIC_UTILS_DEFINE_INC
    %define ASMATIC_UTILS_DEFINE_INC

; size of the types (bytes)
BYTE_SIZE  equ 1 ; db
WORD_SIZE  equ 2 ; dw
DWORD_SIZE equ 4 ; dd
QWORD_SIZE equ 8 ; dq
PTR_SIZE   equ 8 ; pointer, size_t (x86-64)
REG_SIZE   equ 8 ; general register (rax, rdi...)

; sign bit of the integer types (bit n - 1)
INT8_SIGN_BIT  equ 0x80
INT16_SIGN_BIT equ 0x8000
INT32_SIGN_BIT equ 0x80000000
INT64_SIGN_BIT equ 0x8000000000000000

; low / high masks
LOW8_MASK   equ 0xFF               ; bits 0  - 7
HIGH8_MASK  equ 0xFF00             ; bits 8  - 15
LOW16_MASK  equ 0xFFFF             ; bits 0  - 15
HIGH16_MASK equ 0xFFFF0000         ; bits 16 - 31
LOW32_MASK  equ 0xFFFFFFFF         ; bits 0  - 31
HIGH32_MASK equ 0xFFFFFFFF00000000 ; bits 32 - 63

; pointer
null equ 0 ; pointer to nothing
NULL equ 0 ; pointer to nothing

; boolean
false equ 0
true  equ 1
FALSE equ 0
TRUE  equ 1

%endif ; ASMATIC_UTILS_DEFINE_INC
