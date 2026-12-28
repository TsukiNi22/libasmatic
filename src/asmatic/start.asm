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
;**  start.asm
;
;File Description:
;**  _start: entry point without libc, runs the init array, main
;**  (argc, argv, envp, auxv), the fini array, then exit_group.
;**************************************************************;

%include "exception/define.inc"
%include "exception/fatal.inc"
%include "system/args.inc"
%include "system/call.inc"
%include "system/define.inc"
%include "utils/ascii.inc"
%include "utils/define.inc"
%include "utils/macro.inc"
%include "utils/enum.inc"

default rel

; constant used by the atexit function
ATEXIT_MAX equ 32

; the different steps values (only to compare/know where we are)
enum_new STEPS
enum STEPS, STEP_PREINIT, 0
enum STEPS, STEP_INIT
enum STEPS, STEP_MAIN
enum STEPS, STEP_PREFINI
enum STEPS, STEP_FINI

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

; panic if the actual step was already done or in progress (detect 'infinite loop')
%macro _check_step 2

    ; check if the actual step wasn't already started or passed
    cmp [_step], %1
    jb .skip_%1

    ; interrupt the whole program execution
    lea rdi, [%2]
    call panic

.skip_%1: ; allow the skip of the panic throw

%endmacro

section .bss align=NATIVE_SIZE
    ; program arguments
    global _argc:data PTR_SIZE
    global _argv:data PTR_SIZE
    global _environ:data PTR_SIZE
    global _auxv:data PTR_SIZE
    _argc: resq 1    ; number of arguments
    _argv: resq 1    ; char **, ended by NULL
    _environ: resq 1 ; char **, ended by NULL
    _auxv: resq 1    ; pairs (type, value), ended by AUXV_AT_NULL

    ; atexit (executed after main and before fini)
    __prefini_array_start: resq ATEXIT_MAX
    __prefini_array_end: resq 1

    ; exit
    _code: resb 1 ; exit code of main (always 0 before main call, a promise)

    ; utils
    _step: resb 1 ; the step of the _start execution (the 'setup' and 'exit' steps aren't useful and ignored by this counter)
    _origin: resb 1 ; allow origin detection (0 == here, 1 == call) -> only used with _exit

section .rodata align=NATIVE_SIZE
    ; panic's error message (NULL terminated)
    _panic_init:    db "exit0 called during or after init",     ASCII_LF, ASCII_NULL
    _panic_main:    db "exit1 called during or after main",     ASCII_LF, ASCII_NULL
    _panic_prefini: db "exit called during or after prefini",   ASCII_LF, ASCII_NULL
    _panic_fini:    db "exit2 called during or after fini",     ASCII_LF, ASCII_NULL
    _panic_atexit:  db "atexit called during or after prefini", ASCII_LF, ASCII_NULL

section .text
    global _start:function ; entry point

    ; fill the prefini array (runtime)
    global atexit:function

    ; controlled exit point
    global exit:function  ; exit after main
    global _exit:function ; direct exit (same as ~exit3)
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

    ; (ABI) security function for the canary
    global __stack_chk_fail:function
    global stack_smashed:function ; same as __stack_chk_fail (only for a clearer usage)
    stack_smashed equ __stack_chk_fail

    ; include
    extern arraylen     ; array/len
    extern call_rarray_ ; array/call
    extern call_array2_ ; array/call
    extern panic        ; exception/fatal
    extern fatal        ; exception/fatal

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

    ; init the prefini functions array
    lea rax, [__prefini_array_start]
    mov [__prefini_array_end], rax

    ; init the origin
    mov byte [_origin], 1 ; init to 1 if it's switched to 0 then the flow wasn't coming from a call

    ; save r12-15 even if there should be no call before
    push r12
    push r13
    push r14
    push r15

    ; store argc, argv, envp
    add rsp, STACK_SLOT_SIZE * 4               ; set the stack ptr at the origin to get the different arguments from the stack
    mov r12, [rsp + ARGS_ARGC_OFFSET]          ; argc
    lea r13, [rsp + ARGS_ARGV_OFFSET]          ; argv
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
    mov rdx, ARGS_COUNT ; number of args
    call call_array2_

    mov rsp, rbp
    pop rbp

.exit0: ; controlled exit point (callable from external function)

    ; xstyle: ignore-next ASM-STACK-ALIGN (panic never returns and only does syscalls)
    _check_step STEP_INIT, _panic_init
    mov byte [_step], STEP_INIT ; 0 (preinit) -> 1 (init)

    push rbp
    mov rbp, rsp

    _set_args_s

    ; exec init
    lea rdi, [__init_array_start]
    lea rsi, [__init_array_end]
    mov rdx, ARGS_COUNT ; number of args
    call call_array2_

    mov rsp, rbp
    pop rbp

.exit1: ; controlled exit point (callable from external function)

    ; xstyle: ignore-next ASM-STACK-ALIGN (panic never returns and only does syscalls)
    _check_step STEP_MAIN, _panic_main
    mov byte [_step], STEP_MAIN ; 1 (init) -> 2 (main)

    _set_args_r

    ; exec main
    call main

    mov dil, al ; store the main exit value

.exit: ; dil = code | controlled exit point (callable from external function)

    ; xstyle: ignore-next ASM-STACK-ALIGN (panic never returns and only does syscalls)
    _check_step STEP_PREFINI, _panic_prefini
    mov byte [_step], STEP_PREFINI ; 2 (main) -> 3 (prefini)

    mov [_code], dil ; set the exit code (based on the first arg of exit or the main return)

    push rbp
    mov rbp, rsp

    salignz

    ; exec prefini (atexit)
    lea rdi, [__prefini_array_start]
    mov rsi, [__prefini_array_end] ; since it's a custom array the methods is a bit different
    call call_rarray_

    mov rsp, rbp
    pop rbp

.exit2: ; controlled exit point (callable from external function)

    ; xstyle: ignore-next ASM-STACK-ALIGN (panic never returns and only does syscalls)
    _check_step STEP_FINI, _panic_fini
    mov byte [_step], STEP_FINI ; 3 (prefini) -> 4 (fini)

    push rbp
    mov rbp, rsp

    _set_args_s

    ; exec fini
    lea rdi, [__fini_array_start]
    lea rsi, [__fini_array_end]
    call call_rarray_

    mov rsp, rbp
    pop rbp

    ; allow the detection to know the origin of the next instruction (from here or call)
    mov byte [_origin], 0

._exit: ; dil = code | controlled exit point (callable from external function)

    ; detect the flow origin
    mov r10b, [_origin]
    test r10b, r10b
    jz .exit3 ; skip over the code's value override (if it's not from call|jmp _exit)

    ; set the new exit code
    mov [_code], dil

.exit3: ; controlled exit point (callable from external function)

    ; recuperate the main exit value
    movzx edi, byte [_code] ; only the 8 lower bits are used (for security reset all the other bits to 0)

    ; exit syscall
    mov eax, SYS_EXIT_GROUP
    syscall

    ; unreachable code, should never reach here (equivalent to ud2)
    ; xstyle: ignore-next ASM-UNREACHABLE (guard on purpose)
    xor edi, edi ; NULL no custom message
    mov esi, FATAL_UNREACHABLE
    ; xstyle: ignore-next ASM-FALLTHROUGH (fatal never returns)
    call fatal

atexit: ; rdi = function ptr -> void (*)(void)

    ; can only be called before its table execution
    ; xstyle: ignore-next ASM-STACK-ALIGN (panic never returns and only does syscalls)
    _check_step STEP_PREFINI, _panic_atexit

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

; (ABI) security function for the canary
__stack_chk_fail: ; terminate the program
    xor edi, edi ; NULL == no custom message
    mov esi, FATAL_STACK_SMASH
    jmp fatal ; jmp, not a call: the stack is damaged

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
