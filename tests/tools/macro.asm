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
;**  macro.asm
;
;File Description:
;**  Probes of the stack macros of utils/macro.inc (salign, usalign, salignz):
;**  each one returns the rsp values around the macro, read by the unit tests
;**  (tests/inc/macro.cpp). Two qwords returned in rax:rdx (struct of the C++ side).
;**  Probe of the canary macros of system/canary.inc: a buffer that can overflow.
;**************************************************************;

; xstyle: ignore-file ASM-SYMBOL-DECL (stack_smashed is used by the _canary_fini macro)

%include "system/canary.inc"
%include "system/define.inc"
%include "utils/macro.inc"

; included a second time: the include guard must skip it
%include "utils/macro.inc"

default rel

section .text
    global tests_salign:function
    global tests_salignz:function
    global tests_canary:function

    extern stack_smashed ; inc/macro.cpp (the one of start.asm would pull its _start into the tests)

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

tests_canary: ; in: rdi = bytes written in a buffer of 16 bytes | out: rax = 42, stack_smashed when the canary changed
    _canary_init
    sub rsp, 16

    mov rcx, rdi
    mov rdi, rsp
    mov al, 0xFF
    rep stosb
    mov eax, 42

    add rsp, 16
    _canary_fini
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
