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
;**  call.asm
;
;File Description:
;**  call_array / call_rarray: call every function pointer of an array ended by NULL,
;**  first to last / last to first, call_array_ / call_rarray_: same on a range
;**  [start, end) (the init / preinit / fini arrays of the ELF).
;**************************************************************;

%include "exception/define.inc"
%include "utils/define.inc"

default rel

section .text
    global call_array:function
    global call_array_:function
    global call_rarray:function
    global call_rarray_:function

    ; include
    extern arraylen ; array/len

; setup the arguments to call the call_range
%macro _setup 1
    push rdi ; save the array ptr in case (and align the stack)

    ; compute the size
    mov rsi, PTR_SIZE ; item size (ptr = 8 bytes)
    call arraylen

    pop rdi ; get back the array ptr (and cancel the push)

    ; check result
    cmp rax, KO
    je call_range.error

    ; setup args
    mov rsi, rax ; size
    mov rdx, %1  ; step

    ; check if the array is empty
    test rsi, rsi
    jz call_range.exit
%endmacro

call_array: ; rdi = array_ptr, rsi = size
    _setup PTR_SIZE

    ; switch to the real execution
    jmp call_range

call_rarray: ; rdi = array_ptr, rsi = size
    _setup -PTR_SIZE

    ; invert the start & end for the array_ptr
    ; xstyle: ignore-next ASM-FALLTHROUGH (falls into call_range on purpose)
    lea rdi, [rdi + PTR_SIZE * (rsi - 1)]

    ;jmp call_range

call_range: ; rdi = array_ptr, rsi = size, rdx = step

    ; check if the ptr is null (already cheked due to the arraylen call)
    ;test rdi, rdi
    ;jz .error

    ; store the values
    push r12
    push r13
    push r14
    mov r12, rdi ; array_ptr
    mov r13, rsi ; size
    mov r14, rdx ; step

    ; exec each ptr
    .loop:
        ; exec fn
        call [r12]

        add r12, r14 ; inc/dec to the next fn ptr

        ; check for the end
        dec r13
        jnz .loop

    ; get back the stored values
    pop r14
    pop r13
    pop r12

.exit:
    xor eax, eax
    ret

.error:
    mov rax, KO
    ret

; check for null or empty
%macro _check 0
    ; check if the start or end ptr is null
    test rdi, rdi
    jz call_range_.error
    test rsi, rsi
    jz call_range_.error

    ; check if the array is empty
    cmp rdi, rsi
    je call_range_.exit
%endmacro

call_array_: ; rdi = array_start, rsi = array_end
    _check

    ; switch to the real execution
    mov rdx, PTR_SIZE
    jmp call_range_

call_rarray_: ; rdi = array_start, rsi = array_en
    _check

    ; invert start & end
    mov r10, rdi
    lea rdi, [rsi - PTR_SIZE]
    lea rsi, [r10 - PTR_SIZE]

    ; switch to the real execution
    ; xstyle: ignore-next ASM-FALLTHROUGH (falls into call_range_ on purpose)
    mov rdx, -PTR_SIZE
    ;jmp call_range_

call_range_: ; rdi = array_start, rsi = array_end, rdx = step

    ; store the values
    push r12
    push r13
    push r14
    mov r12, rdi ; array_start
    mov r13, rsi ; array_end
    mov r14, rdx ; step

    ; exec each ptr
    .loop:
        ; exec fn
        call [r12]

        add r12, r14 ; inc to the next fn ptr

        ; check for the end
        cmp r12, r13
        jne .loop

    ; get back the stored values
    pop r14
    pop r13
    pop r12

.exit:
    xor eax, eax
    ret

.error:
    mov rax, KO
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
