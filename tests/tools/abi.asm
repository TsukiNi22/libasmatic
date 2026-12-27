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
;**  abi.asm
;
;File Description:
;**  Test helpers of the calling convention: tests_call runs a function with
;**  stack arguments and magic callee-saved registers, tests_probe0-3 log how
;**  they are called (registers, stack arguments, stack alignment).
;**************************************************************;

; xstyle: ignore-file ASM-SYMBOL-DECL, ASM-UNREACHABLE, ASM-FALLTHROUGH (the probes are made by the probe macro: labels and ret inside it)

default rel

; TestsCall (tests/tools/abi.hpp)
CALL_FN      equ 0  ; function to call
CALL_ARGS    equ 8  ; rdi, rsi, rdx (3 qwords)
CALL_STACK   equ 32 ; pointer to the stack arguments
CALL_NSTACK  equ 40 ; number of stack arguments
CALL_RET     equ 48 ; out: rax of the function
CALL_REGS_OK equ 56 ; out: 1 if rbx, rbp, r12-r15 and rsp are kept

; TestsEntry (tests/tools/abi.hpp): id, rdi, rsi, rdx, rcx, r8, r9, 3 stack slots, aligned
ENTRY_SIZE  equ 11 * 8
LOG_MAX     equ 64
STACK_SEEN  equ 3

section .bss align=8
    global tests_log:data (ENTRY_SIZE * LOG_MAX)
    global tests_log_len:data 8
    global tests_garble:data 8
    tests_log: resb ENTRY_SIZE * LOG_MAX ; one entry per probe call
    tests_log_len: resq 1                ; number of entries
    tests_garble: resq 1                 ; number of stack arguments the probes overwrite (the callee owns them)
    saved_rsp: resq 1                    ; rsp of tests_call before the stack arguments
    call_rsp: resq 1                     ; rsp just before the call

section .text
    global tests_call:function
    global tests_probe0:function, tests_probe1:function, tests_probe2:function, tests_probe3:function

; magic values of the callee-saved registers
%define MAGIC_RBX 0x1111111111111111
%define MAGIC_RBP 0x2222222222222222
%define MAGIC_R12 0x3333333333333333
%define MAGIC_R13 0x4444444444444444
%define MAGIC_R14 0x5555555555555555
%define MAGIC_R15 0x6666666666666666

; compare a register to its magic value, clear r11 (= regs ok) if different
%macro check_reg 2
    mov r10, %2
    cmp %1, r10
    je %%ok
    xor r11d, r11d
%%ok:
%endmacro

tests_call: ; rdi = TestsCall *
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    push rdi ; the struct (rsp is now 16-aligned)
    mov [saved_rsp], rsp

    ; keep rsp 16-aligned after the stack arguments
    mov rcx, [rdi + CALL_NSTACK]
    test cl, 1
    jz .even
    sub rsp, 8
.even:

    ; push the stack arguments, the last one first
    mov rsi, [rdi + CALL_STACK]
    .push:
        test rcx, rcx
        jz .pushed
        dec rcx
        push qword [rsi + rcx * 8]
        jmp .push
.pushed:

    ; arguments, then the magic callee-saved registers
    mov rax, [rdi + CALL_FN]
    mov rsi, [rdi + CALL_ARGS + 8]
    mov rdx, [rdi + CALL_ARGS + 16]
    mov rdi, [rdi + CALL_ARGS]
    mov rbx, MAGIC_RBX
    mov rbp, MAGIC_RBP
    mov r12, MAGIC_R12
    mov r13, MAGIC_R13
    mov r14, MAGIC_R14
    mov r15, MAGIC_R15
    mov [call_rsp], rsp
    call rax

    ; check what the function had to keep
    mov r11d, 1
    cmp rsp, [call_rsp]
    je .rsp_ok
    xor r11d, r11d
.rsp_ok:
    check_reg rbx, MAGIC_RBX
    check_reg rbp, MAGIC_RBP
    check_reg r12, MAGIC_R12
    check_reg r13, MAGIC_R13
    check_reg r14, MAGIC_R14
    check_reg r15, MAGIC_R15

    ; results
    mov rsp, [saved_rsp]
    pop rdi
    mov [rdi + CALL_RET], rax
    mov [rdi + CALL_REGS_OK], r11
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

; log the call (id, registers, stack arguments, alignment), then clobber every caller-saved register
%macro probe 1
tests_probe%1:
    mov rax, [tests_log_len]
    cmp rax, LOG_MAX
    jae %%full
    imul rax, rax, ENTRY_SIZE
    lea r10, [tests_log]
    add r10, rax
    mov qword [r10], %1
    mov [r10 + 8], rdi
    mov [r10 + 16], rsi
    mov [r10 + 24], rdx
    mov [r10 + 32], rcx
    mov [r10 + 40], r8
    mov [r10 + 48], r9
    %assign SLOT 0
    %rep STACK_SEEN
        mov rax, [rsp + 8 + SLOT * 8]
        mov [r10 + 56 + SLOT * 8], rax
        %assign SLOT SLOT + 1
    %endrep
    ; System V: rsp + 8 is 16-aligned at the entry of a function
    lea rax, [rsp + 8]
    and eax, 15
    sete al
    movzx eax, al
    mov [r10 + 80], rax
    inc qword [tests_log_len]
%%full:

    ; the callee owns its stack arguments: overwrite them
    mov rcx, [tests_garble]
    lea r10, [rsp + 8]
%%garble:
    test rcx, rcx
    jz %%clobber
    mov qword [r10], -1
    add r10, 8
    dec rcx
    jmp %%garble
%%clobber:
    mov rax, -1
    mov rdi, rax
    mov rsi, rax
    mov rdx, rax
    mov rcx, rax
    mov r8, rax
    mov r9, rax
    mov r10, rax
    mov r11, rax
    ret
%endmacro

    probe 0
    probe 1
    probe 2
    probe 3

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
