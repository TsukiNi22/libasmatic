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
;**  start.asm
;
;File Description:
;**  _start: entry point without libc, runs the init array, main
;**  (argc, argv, envp, auxv), the fini array, then exit_group.
;**************************************************************;

%include "system/call.inc"
%include "system/define.inc"
%include "utils/define.inc"

default rel

section .bss
    global _argc, _argv, environ, auxv
    _argc: resq 1   ; number of arguments
    _argv: resq 1   ; char **, ended by NULL
    environ: resq 1 ; char **, ended by NULL
    auxv: resq 1    ; pairs (type, value), ended by AT_NULL

section .text
    global _start ; entry point

    ; controled exit point
    global exit:function  ; exit after main
    global exit0:function ; exit before main (skip preinit)
    global exit1:function ; exit before main (skip init)
    global exit2:function ; exit after main (skip fini)
    exit  equ _start.exit
    exit0 equ _start.exit0
    exit1 equ _start.exit1
    exit2 equ _start.exit2

    ; include
    extern arraylen ; array/len
    extern call_rarray_ ; array/call
    extern call_array2_ ; array/call

    ; exec before main (arrays filled by the linker)
    extern __preinit_array_start
    extern __preinit_array_end
    extern __init_array_start
    extern __init_array_end

    extern main ; main ._. what do you want me to say ?

    ; exec after main (arrays filled by the linker)
    extern __fini_array_start
    extern __fini_array_end

_start: ; in: [rsp] = argc, [rsp + 8] = argv, then NULL, envp, NULL, auxv | out: none (exit)
    xor ebp, ebp ; ABI (Linux, x86-64)

    ; save r12-15 even if there should be no call before
    push r12
    push r13
    push r14
    push r15

    ; store argc, argv, envp
    add rsp, STACK_SLOT_SIZE * 4               ; set the stack ptr at the origin to get the different arguments from the stack
    mov r12, [rsp]                             ; argc
    lea r13, [rsp + STACK_SLOT_SIZE]           ; argv
    lea r14, [r13 + r12 * PTR_SIZE + PTR_SIZE] ; envp
    sub rsp, STACK_SLOT_SIZE * 4               ; set back the stack ptr

    ; store auxv using the computed size of the environ
    mov rdi, r14
    mov rsi, PTR_SIZE ; size of the ptr stored in the envp
    call arraylen
    lea r15, [r14 + rax * PTR_SIZE + PTR_SIZE] ; auxv

    ; store them in the globals (readable by any function, even before main)
    mov [_argc], r12
    mov [_argv], r13
    mov [environ], r14
    mov [auxv], r15

    ; store the different args in the stack to access them
    push r15 ; auxv (arg4)
    push r14 ; envp (arg3)
    push r13 ; argv (arg2)
    push r12 ; argc (arg1)

    ; exec preinit
    mov rdi, __preinit_array_start
    mov rsi, __preinit_array_end
    mov rdx, 4 ; number of args
    call call_array2_

.exit0: ; controled exit point (collable from external function)

    ; exec init
    mov rdi, __init_array_start
    mov rsi, __init_array_end
    mov rdx, 4 ; number of args
    ; xstyle: ignore-next ASM-STACK-ALIGN (exit points not finished: stack of a jump from a function)
    call call_array2_

.exit1: ; controled exit point (collable from external function)

    ; main (remove the arg from the stack 2 in 1 use)
    pop rdi ; argc
    pop rsi ; argv
    pop rdx ; envp
    pop rcx ; auxv
    ; xstyle: ignore-next ASM-STACK-ALIGN (exit points not finished: stack of a jump from a function)
    call main

.exit: ; controled exit point (collable from external function)

    push rax ; store the main exit value
    sub rsp, STACK_SLOT_SIZE ; align on mult of STACK_ALIGN

    ; exec fini
    mov rdi, __fini_array_start
    mov rsi, __fini_array_end
    call call_rarray_

    add rsp, STACK_SLOT_SIZE ; cancel the alignement
    pop rdi ; recuperate the main exit value

.exit2: ; controled exit point (collable from external function)

    ; recover r12-15 even if there should be no call before
    pop r15
    pop r14
    pop r13
    pop r12

    ; exit syscall
    mov eax, SYS_EXIT_GROUP
    syscall

    ; if this is reach idk how and why, something dark is happening here O_o
    ud2 ; should never be able to execute that instruction
