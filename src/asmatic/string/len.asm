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
;**  10/12/2026 by Tsukini
;
;File Name:
;**  len.asm
;
;File Description:
;**  strlen: length of a NULL-terminated string,
;**  -1 (KO) when the pointer is NULL.
;**************************************************************;

%include "exception/define.inc"

default rel

section .text
    global strlen:function

strlen: ; rdi = array
    or rax, KO

    ; check for null
    test rdi, rdi
    jz .exit ; exit with error value

    ; loop
    .loop:
        inc rax ; inc i

        ; check for null
        cmp byte [rdi + rax], 0
        jne .loop

.exit:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
