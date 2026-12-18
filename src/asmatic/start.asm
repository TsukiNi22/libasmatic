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
;**  start.asm
;
;File Description:
;**  _start: entry point without libc, runs the init array, main
;**  (argc, argv, envp, auxv), the fini array, then exit_group.
;**************************************************************;

%include "exception/define.inc"
%include "system/call.inc"
%include "system/define.inc"
%include "utils/define.inc"
%include "utils/macro.inc"

default rel

; constant used by the atexit function
ATEXIT_MAX equ 32

section .bss align=8
    ; program arguments
    global _argc:data PTR_SIZE
    global _argv:data PTR_SIZE
    global _environ:data PTR_SIZE
    global _auxv:data PTR_SIZE
    _argc: resq 1    ; number of arguments
    _argv: resq 1    ; char **, ended by NULL
    _environ: resq 1 ; char **, ended by NULL
    _auxv: resq 1    ; pairs (type, value), ended by AT_NULL

    ; atexit (executed after main and before fini)
    __prefini_array_start: resq ATEXIT_MAX
    __prefini_array_end: resq 1

    ; exit
    _code: resb 1 ; exit code of main (always 0 before main call, a promise)
    _origin: resb 1 ; allow origin dection (0 == here, 1 == call) -> only used with _exit

section .text
    global _start:function ; entry point

    ; fill the prefini array (runtime)
    global atexit:function

    ; controled exit point
    global exit:function  ; exit after main
    global _exit:function ; direct exit (same has ~exit3)
    global exit0:function ; exit before main (skip preinit)
    global exit1:function ; exit before main (skip init)
    global exit2:function ; exit after main (skip prefini)
    global exit3:function ; exit after main (skip fini)
    exit  equ _start.exit
    _exit equ _start._exit
    exit0 equ _start.exit0
    exit1 equ _start.exit1
    exit2 equ _start.exit2
    exit3 equ _start.exit3

    ; include
    extern arraylen     ; array/len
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

; store the different args in the stack to access them
%macro _set_args_s 0
    salignz
    push [_auxv]    ; auxv (arg4)
    push [_environ] ; envp (arg3)
    push [_argv]    ; argv (arg2)
    push [_argc]    ; argc (arg1)
%endmacro

%macro _set_args_r 0
    salignz
    mov rcx, [_auxv]    ; auxv (arg4)
    mov rdx, [_environ] ; envp (arg3)
    mov rsi, [_argv]    ; argv (arg2)
    mov rdi, [_argc]    ; argc (arg1)
%endmacro

_start: ; in: [rsp] = argc, [rsp + 8] = argv, then NULL, envp, NULL, auxv | out: none (exit)
    xor ebp, ebp ; ABI (Linux, x86-64)

    ; init the prefini functions array
    lea rax, [__prefini_array_start]
    mov [__prefini_array_end], rax

    ; init the origin
    mov byte [_origin], 1 ; init to 1 if it's switched to 0 then the flow wasn't comming from a call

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
    mov [_environ], r14
    mov [_auxv], r15

    ; recover r12-15 even if there should be no call before
    pop r15
    pop r14
    pop r13
    pop r12

    push rbp
    mov rbp, rsp

    _set_args_s

    ; exec preinit
    lea rdi, [__preinit_array_start]
    lea rsi, [__preinit_array_end]
    mov rdx, 4 ; number of args
    call call_array2_

    mov rsp, rbp
    pop rbp

.exit0: ; controled exit point (collable from external function)

    push rbp
    mov rbp, rsp

    _set_args_s

    ; exec init
    lea rdi, [__init_array_start]
    lea rsi, [__init_array_end]
    mov rdx, 4 ; number of args
    call call_array2_

    mov rsp, rbp
    pop rbp

.exit1: ; controled exit point (collable from external function)

    _set_args_r

    ; exec main
    call main

    mov dil, al ; store the main exit value

.exit: ; dil = code | controled exit point (collable from external function)

    mov [_code], dil ; set the exit code (based on the first arg of exit or the main return)

    push rbp
    mov rbp, rsp

    salignz

    ; exec preinit (atexit)
    lea rdi, [__prefini_array_start]
    mov rsi, [__prefini_array_end] ; since it's a custom array the methods is a bit different
    call call_rarray_

    mov rsp, rbp
    pop rbp

.exit2: ; controled exit point (collable from external function)

    push rbp
    mov rbp, rsp

    _set_args_s

    ; exec fini
    lea rdi, [__fini_array_start]
    lea rsi, [__fini_array_end]
    call call_rarray_

    mov rsp, rbp
    pop rbp

    ; allow the dection to know the orign of the next instruction (from here or call)
    mov byte [_origin], 0

._exit: ; dil = code | controled exit point (collable from external function)

    ; detect the flow origin
    mov r10b, [_origin]
    test r10b, r10b
    jz .exit3 ; skip over the code's value override (if it's not from call|jmp _exit)

    ; set the new exit code
    mov [_code], dil

.exit3: ; controled exit point (collable from external function)

    ; recuperate the main exit value
    movzx edi, byte [_code] ; only the 8 lower bits are used (for security reset all the other bits to 0)

    ; exit syscall
    mov eax, SYS_EXIT_GROUP
    syscall

    ; if this is reach idk how and why, something dark is happening here O_o
    ud2 ; should never be able to execute that instruction

atexit: ; rdi = function ptr -> void (*)(void)

    ; check the ptr
    test rdi, rdi
    jz .error

    ; check the size of the array
    mov r10, [__prefini_array_end]
    lea r11, [__prefini_array_start + ATEXIT_MAX * PTR_SIZE]
    cmp r10, r11
    jae .error

    ; store the ptr
    mov [r10], rdi
    add r10, PTR_SIZE
    mov [__prefini_array_end], r10

.exit: ; label not used but only here for separation
    xor eax, eax
    ret

.error:
    mov rax, KO
    ret
