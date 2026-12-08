;**************************************************************;
;
; ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
; ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
;  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
;  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
; ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
; ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝
;
; Edition:
; ##  @date 08/12/2026 by @author Tsukini
;
; File Name:
; ##  @file asm_strlen.asm
;
; File Description:
; ##  size_t asm_strlen(const char *str): length of a C string
; ##  (0 for a NULL pointer)
;**************************************************************;

default rel ; PIC: linkable in a PIE

section .note.GNU-stack noalloc noexec nowrite progbits ; no executable stack

section .text
    global asm_strlen

asm_strlen: ; in: rdi | out: rax
    xor rax, rax
    test rdi, rdi
    jz .end
    .loop:
        cmp byte [rdi + rax], 0
        je .end
        inc rax
        jmp .loop
    .end:
        ret
