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
;**  18/12/2026 by Tsukini
;
;File Name:
;**  call2.asm
;
;File Description:
;**  call_array2_ / call_rarray2_: call_array_ / call_rarray_ with n arguments taken
;**  from the caller stack, passed in rdi, rsi, rdx, rcx, r8, r9, the others on the stack.
;**************************************************************;

%include "exception/define.inc"
%include "system/define.inc"
%include "system/limits.inc"
%include "utils/define.inc"
%include "utils/macro.inc"

default rel

section .text
    global call_array2_:function
    global call_rarray2_:function

; check for null or empty
%macro _check 0
    ; check if the start or end ptr is null
    test rdi, rdi
    jz call_range2_.error
    test rsi, rsi
    jz call_range2_.error

    ; check if the array is empty
    cmp rdi, rsi
    je call_range2_.exit
%endmacro

call_array2_: ; rdi = array_start, rsi = array_end, rdx = number of arguments to pass from stack
    _check

    ; switch to the real execution
    mov rcx, PTR_SIZE
    jmp call_range2_

call_rarray2_: ; rdi = array_start, rsi = array_end, rdx = number of arguments to pass from stack
    _check

    ; invert start & end
    mov r10, rdi
    lea rdi, [rsi - PTR_SIZE]
    lea rsi, [r10 - PTR_SIZE]

    ; switch to the real execution
    ; xstyle: ignore-next ASM-FALLTHROUGH (falls into call_range2_ on purpose)
    mov rcx, -PTR_SIZE
    ;jmp call_range2_

call_range2_: ; rdi = array_start, rsi = array_end, rdx = number of arguments to pass from stack, rcx = step

    ; store the values
    push r12
    push r13
    push r14
    push r15
    push rbx
    salign ; to cancel the future miss-align rbp push later
    mov r12, rdi ; array_start
    mov r13, rsi ; array_end
    mov r14, rdx ; args number
    lea r15, [rsp + STACK_SLOT_SIZE + STACK_SLOT_SIZE * 6] ; save the ptr to extract arg from the stack (start of the arg)
    mov rbx, rcx ; step

    push rbp
    mov rbp, rsp

    ; skip over the stack alloc if there is less or 6 arguments to get
    cmp r14, REG_ARGS_MAX
    jbe .skip

    ; compute the place neede in the stack
    lea r10d, [r14 - REG_ARGS_MAX]
    shl r10d, 3 ; * STACK_SLOT_SIZE (8)

    ; reserve the stack place
    sub rsp, r10
    salignz ; align (otherwhise the argument will be off from 1 if the first arg is realigned after)

.skip: ; point to skip stack alloc if not needed (the number of arguments is less or equal 6)

    ; get back n argument from the stack
    call set_args

    ; exec each ptr
    .loop:

        ; init each time the rsi/rdi/rdx/rcx/r8/r9 & stack (due to the potential 'reset' at each external call)
        call set_args

        ; exec fn
        call [r12]

        add r12, rbx ; inc to the next fn ptr

        ; check for the end
        cmp r12, r13
        jne .loop

    mov rsp, rbp
    pop rbp

    ; get back the stored values
    usalign
    pop rbx
    pop r15
    pop r14
    pop r13
    pop r12

.exit:
    xor eax, eax
    ret

.error:
    mov rax, KO
    ; xstyle: ignore-next ASM-FRAME (.error is only reached by _check, before push rbp)
    ret

; get the next arg in the stack order and put it in the given reg/mem/ect... (exit on args limit)
%assign _index 0
%macro get 1
    ; get the nth arg
    mov %1, [r15 + STACK_SLOT_SIZE * _index]
    %assign _index _index + 1

    ; check if at the end of the arg to get
    cmp r14, _index
    je .exit
%endmacro

; set the register argument rdi/rsi/rdx/rcx/r8/r9 & stack from the n stack arguments)
set_args: ; r14 = args number, r15 = start of the args in stack

    ; check if the args number is only 6 or less in size
    cmp r14, REG_ARGS_MAX
    jbe .reg

    ; only for the arguments after the 6th (thoses who goes in the stack)

    ; setup arg for source & destination
    lea rsi, [r15 + STACK_SLOT_SIZE * REG_ARGS_MAX] ; start of the arg
    lea rdi, [rsp + STACK_SLOT_SIZE] ; start of the emplacement for the copy (skip the return address of set_args)
    lea ecx, [r14 - REG_ARGS_MAX] ; number of arg left
    rep movsq

.reg: ; setup up to the 6th argument

    get rdi ; arg1
    get rsi ; arg2
    get rdx ; arg3
    get rcx ; arg4
    get r8  ; arg5
    get r9  ; arg6

.exit:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
