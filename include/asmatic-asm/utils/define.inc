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
;**  define.inc
;
;File Description:
;**  Generic values that are not limits: sizes of the types in bytes,
;**  sign bit and low / high masks of the integer types, NULL, TRUE / FALSE,
;**  EOF and the non printable ASCII characters.
;**************************************************************;

%ifndef ASMATIC_UTILS_DEFINE_INC
    %define ASMATIC_UTILS_DEFINE_INC

; size of the types (bytes)
BYTE_SIZE  equ 1 ; db
WORD_SIZE  equ 2 ; dw
DWORD_SIZE equ 4 ; dd
QWORD_SIZE equ 8 ; dq
PTR_SIZE   equ 8 ; pointer, size_t (x86-64)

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

; end of file / input (same value as KO)
eof equ -1
EOF equ -1

; non printable ASCII characters (same list as utils::iomanip::Char of libutils,
ASCII_NUL equ 0   ; Null
ASCII_SOH equ 1   ; Start of Header
ASCII_STX equ 2   ; Start of Text
ASCII_ETX equ 3   ; End of Text
ASCII_EOT equ 4   ; End of Transmission
ASCII_ENQ equ 5   ; Enquiry
ASCII_ACK equ 6   ; Acknowledge
ASCII_BEL equ 7   ; Bell
ASCII_BS  equ 8   ; Backspace
ASCII_HT  equ 9   ; Horizontal Tab
ASCII_LF  equ 10  ; Line Feed
ASCII_VT  equ 11  ; Vertical Tab
ASCII_FF  equ 12  ; Form Feed
ASCII_CR  equ 13  ; Carriage Return
ASCII_SO  equ 14  ; Shift Out
ASCII_SI  equ 15  ; Shift In
ASCII_DLE equ 16  ; Data Link Escape
ASCII_DC1 equ 17  ; Device Control 1
ASCII_DC2 equ 18  ; Device Control 2
ASCII_DC3 equ 19  ; Device Control 3
ASCII_DC4 equ 20  ; Device Control 4
ASCII_NAK equ 21  ; Negative Acknowledge
ASCII_SYN equ 22  ; Synchronous Idle
ASCII_ETB equ 23  ; End of Transmission Block
ASCII_CAN equ 24  ; Cancel
ASCII_EM  equ 25  ; End of Medium
ASCII_SUB equ 26  ; Substitute
ASCII_ESC equ 27  ; Escape
ASCII_FS  equ 28  ; File Separator
ASCII_GS  equ 29  ; Group Separator
ASCII_RS  equ 30  ; Record Separator
ASCII_US  equ 31  ; Unit Separator
ASCII_DEL equ 127 ; Delete

%endif ; ASMATIC_UTILS_DEFINE_INC
