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
;**  26/12/2026 by Tsukini
;
;File Name:
;**  ascii.inc
;
;File Description:
;**  Characters: EOF and the non printable ASCII characters (ASCII_*).
;**************************************************************;

%ifndef ASMATIC_UTILS_ASCII_INC
    %define ASMATIC_UTILS_ASCII_INC

; end of file / input (same value as KO)
eof equ -1
EOF equ -1

; non printable ASCII characters (same list as utils::iomanip::Char of libutils)
ASCII_NULL equ 0   ; Null
ASCII_SOH  equ 1   ; Start of Header
ASCII_STX  equ 2   ; Start of Text
ASCII_ETX  equ 3   ; End of Text
ASCII_EOT  equ 4   ; End of Transmission
ASCII_ENQ  equ 5   ; Enquiry
ASCII_ACK  equ 6   ; Acknowledge
ASCII_BEL  equ 7   ; Bell
ASCII_BS   equ 8   ; Backspace
ASCII_HT   equ 9   ; Horizontal Tab
ASCII_LF   equ 10  ; Line Feed
ASCII_VT   equ 11  ; Vertical Tab
ASCII_FF   equ 12  ; Form Feed
ASCII_CR   equ 13  ; Carriage Return
ASCII_SO   equ 14  ; Shift Out
ASCII_SI   equ 15  ; Shift In
ASCII_DLE  equ 16  ; Data Link Escape
ASCII_DC1  equ 17  ; Device Control 1
ASCII_DC2  equ 18  ; Device Control 2
ASCII_DC3  equ 19  ; Device Control 3
ASCII_DC4  equ 20  ; Device Control 4
ASCII_NAK  equ 21  ; Negative Acknowledge
ASCII_SYN  equ 22  ; Synchronous Idle
ASCII_ETB  equ 23  ; End of Transmission Block
ASCII_CAN  equ 24  ; Cancel
ASCII_EM   equ 25  ; End of Medium
ASCII_SUB  equ 26  ; Substitute
ASCII_ESC  equ 27  ; Escape
ASCII_FS   equ 28  ; File Separator
ASCII_GS   equ 29  ; Group Separator
ASCII_RS   equ 30  ; Record Separator
ASCII_US   equ 31  ; Unit Separator
ASCII_DEL  equ 127 ; Delete

%endif ; ASMATIC_UTILS_ASCII_INC
