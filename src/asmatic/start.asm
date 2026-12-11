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
;**  09/12/2026 by Tsukini
;
;File Name:
;**  start.asm
;
;File Description:
;**  _start: entry point without libc, runs the init array, main
;**  (argc, argv, envp, auxv), the fini array, then exit_group.
;**************************************************************;

%include "system/call.inc"

section .text
    global _start ; entry point

    ; include
    extern arraylen ; array/len

    ; exec before main
    extern __init_array_start
    extern __init_array_end

    extern main ; main ._. what do you want me to say ?

    ; exec after main
    extern __fini_array_start
    extern __fini_array_end

_start: ; in: [rsp] = argc, [rsp + 8] = argv, then NULL, envp, NULL, auxv | out: none (exit)
    ; save r12-15 even if there should be no call before
    push r12
    push r13
    push r14
    push r15

    ; store argc, argv, envp
    mov r12, [rsp]               ; argc
    lea r13, [rsp + 8]           ; argv
    lea r14, [r13 + r12 * 8 + 8] ; envp

    ; store auxv using the computed size of the environ
    mov rdi, r14
    mov rsi, 8 ; size of the ptr stored in the envp
    call arraylen
    lea r15, [r14 + rax * 8 + 8] ; auxv

    ; exec init
    mov rdi, __init_array_start
    mov rsi, __init_array_end
    call exec_fn_array

    ; main
    mov rdi, r12 ; argc
    mov rsi, r13 ; argv
    mov rdx, r14 ; envp
    mov rcx, r15 ; auxv
    call main

    push rax ; store the main exit value

    ; exec fini
    mov rdi, __fini_array_start
    mov rsi, __fini_array_end
    call exec_fn_array

    pop rdi ; recuperate the main exit value

.exit:
    ; recover r12-15 even if there should be no call before
    push r15
    push r14
    push r13
    push r12

    ; exit syscall
    mov eax, SYS_EXIT_GROUP
    syscall

    ; should never be able to execute that line
    ret ; just in case something went wrong idk

exec_fn_array: ; rdi = array_start, rsi = array_end
    xor rax, rax

    ; check if the array is empty
    cmp rdi, rsi
    je .exit

    ; store the values
    push r12
    push r13
    mov r12, rdi ; array_start
    mov r13, rsi ; array_end

    ; exec each ptr
    .loop:
        ; exec fn
        call [r12]

        add r12, 8 ; inc to the next fn ptr

        ; check for the end
        cmp r12, r13
        jne .loop

    ; get back the stored values
    pop r13
    pop r12

.exit:
    ret
