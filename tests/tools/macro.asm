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
;**  macro.asm
;
;File Description:
;**  Probes of the stack macros of utils/macro.inc (salign, usalign, salignz):
;**  each one returns the rsp values around the macro, read by the unit tests
;**  (tests/inc/macro.cpp). Two qwords returned in rax:rdx (struct of the C++ side).
;**************************************************************;

%include "system/define.inc"
%include "utils/macro.inc"

; included a second time: the include guard must skip it
%include "utils/macro.inc"

default rel

section .text
    global tests_salign:function
    global tests_salignz:function

tests_salign: ; in: none | out: rax = bytes taken by salign, rdx = bytes left after usalign
    mov rax, rsp
    mov rdx, rsp
    salign
    sub rax, rsp ; STACK_SLOT_SIZE expected
    usalign
    sub rdx, rsp ; 0 expected: back to the start
    ret

tests_salignz: ; in: rdi = bytes moved down before the macro (0-15) | out: rax = rsp before salignz, rdx = rsp after
    mov r8, rsp ; rsp of the return (r8: caller-saved, nothing to restore)
    sub rsp, rdi
    mov rax, rsp
    salignz
    mov rdx, rsp
    mov rsp, r8
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
