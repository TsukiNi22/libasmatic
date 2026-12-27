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
;**  len.asm
;
;File Description:
;**  arraylen: number of items of an array ended by an all-zero
;**  item (item size in bytes given), -1 (KO) on error.
;**************************************************************;

%include "exception/define.inc"

default rel

section .text
    global arraylen:function ; len of simple array

arraylen: ; rdi = ptr, rsi = item size
    or rax, KO

    ; check for null
    test rdi, rdi
    jz .exit ; exit with error value

    ; check for invalid item size
    test rsi, rsi
    jz .exit ; exit with error value

    ; loop
    xor r10d, r10d ; offset = 0, only for the edge case first add to rdi (ptr)
    .loop:
        add rdi, r10 ; set the ptr to the next item if the check was break before the end

        inc rax ; inc i
        mov r10, rsi ; offset = item size

        ; check for null
        .check:
            ; if at least one is not 0
            cmp byte [rdi], 0
            jne .loop

            ; continue until no byte left and din't break
            inc rdi ; inc ptr
            dec r10 ; dec offset
            jnz .check

.exit:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
