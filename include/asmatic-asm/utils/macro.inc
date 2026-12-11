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
;**  macro.inc
;
;File Description:
;**  Stack alignment macros (System V: rsp multiple of STACK_ALIGN before a call):
;**  salign / usalign when rsp is known to be off by 8,
;**  salignz when its alignment is unknown (low bits of rsp set to zero, no undo).
;**************************************************************;

%ifndef ASMATIC_UTILS_MACRO_INC
    %define ASMATIC_UTILS_MACRO_INC

%include "system/define.inc"

; align rsp known to be off by 8 (entry of a function, odd number of push)
%macro salign 0
    sub rsp, STACK_SLOT_SIZE ; one empty slot
%endmacro

; undo salign
%macro usalign 0
    add rsp, STACK_SLOT_SIZE ; remove the empty slot
%endmacro

; align rsp whatever its value, no undo: the old rsp is lost (no register used, flags changed by the and)
%macro salignz 0
    and rsp, -STACK_ALIGN ; down to a multiple of STACK_ALIGN (0 or 8 bytes)
%endmacro

%endif ; ASMATIC_UTILS_MACRO_INC
