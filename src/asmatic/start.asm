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
;**  29/12/2026 by Tsukini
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
%include "system/define.inc"
%include "system/call.inc"
%include "system/args.inc"
%include "system/tls.inc"
%include "utils/ascii.inc"
%include "utils/constant.inc"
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
    jmp panic ; never returns (jmp and not a call due to the potential stack missalign and don't need the ret address since it never return)

.skip_%1: ; allow the skip of the panic throw

%endmacro

section .rodata align=NATIVE_SIZE
    ; panic's error message (NULL terminated)
    _panic_init:    db "exit0 called during or after init",     ASCII_LF, ASCII_NULL
    _panic_main:    db "exit1 called during or after main",     ASCII_LF, ASCII_NULL
    _panic_prefini: db "exit called during or after prefini",   ASCII_LF, ASCII_NULL
    _panic_fini:    db "exit2 called during or after fini",     ASCII_LF, ASCII_NULL
    _panic_atexit:  db "atexit called during or after prefini", ASCII_LF, ASCII_NULL

section .bss align=TLS_ALIGN
    ; memory space indexed by fs (hardcoded for now)
    tls_block: resb TLS_SIZE ; maybe replaced by a dynmique alloc in the future (when the mem* section will be done)
    alignb TLS_ALIGN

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

    ; started by ld.so (0 = no, static / static PIE)
    _base: resb 1 ; true or false

    ; exit
    _code: resb 1 ; exit code of main (always 0 before main call, a promise)

    ; utils
    _step: resb 1 ; the step of the _start execution (the 'setup' and 'exit' steps aren't useful and ignored by this counter)
    _origin: resb 1 ; allow origin detection (false == here, true == call) -> only used with _exit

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

    ; used to compute the shift due to PIE
    extern __ehdr_start ; start of the ELF header

    ; dynamic section (weak: doesn't exist in a non PIE)
    extern _DYNAMIC:weak

_start: ; in: [rsp] = argc, [rsp + 8] = argv, then NULL, envp, NULL, auxv | out: none (exit)
    xor ebp, ebp ; ABI (Linux, x86-64)

    ; init the prefini functions array
    lea rax, [__prefini_array_start]
    mov [__prefini_array_end], rax

    ; init the origin
    mov byte [_origin], true ; init to true if it's switched to false then the flow wasn't coming from a call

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

    ; check if there is a ld.so or not for future PIE computing
    call base_setup

    ; corect the differnet address due to PIE (also use _base)
    ; this apply to everything in the program but needed _base and the end of this function need the correction (otherwhise that will have been put before the tls_setup call)
    call pie_reloc

    ; setup fs (thread pointer) and other values, before the first function of the arrays (preinit)
    ; without it any varibale using fs will result in a crash
    call tls_setup

    ; ld.so already ran the preinit array
    cmp byte [_base], false
    jne .exit0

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

    _check_step STEP_MAIN, _panic_main
    mov byte [_step], STEP_MAIN ; 1 (init) -> 2 (main)

    _set_args_r

    ; exec main
    call main

    mov dil, al ; store the main exit value

.exit: ; dil = code | controlled exit point (callable from external function)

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
    mov byte [_origin], false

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
    ; xstyle: ignore-next ASM-UNREACHABLE (safety on purpose: only run if the exit syscall returns)
    xor edi, edi ; default message
    mov esi, FATAL_UNREACHABLE
    jmp fatal ; never returns (jmp and not a call due to the potential stack missalign and don't need the ret address since it never return)

atexit: ; rdi = function ptr -> void (*)(void)

    ; can only be called before its table execution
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

; check if the program is started by ld.so or not (0 = no ld.so linked)
; use the PT_INTERP header and not AUXV_AT_BASE since it's at 0 when the program is started with 'ld.so ./prog'
base_setup: ; nothing

    ; get the program headers (from the ELF header, don't need the auxv)
    lea rax, [__ehdr_start] ; address of the ELF header
    movzx ecx, word [rax + EHDR_OFFSET_PHNUM] ; number of element in the PHDR data table (only 2 bytes in the ELF header)
    add rax, [rax + EHDR_OFFSET_PHOFF] ; ptr of the PHDR data table (the value stored is an offset from the ELF header)

    ; search the PT_INTERP (path of the ld.so, only there if the program is linked with one)
    .phdr: ; loop while not at the end

        ; check for the end
        test ecx, ecx
        jz .exit ; no PHDR_PT_INTERP, the program has no ld.so (static or static PIE), _base stay at 0 (.bss)

        ; check if it's the wanted header
        cmp dword [rax], PHDR_PT_INTERP ; tag
        je .break ; found

        ; advance to the next 'case' to check
        add rax, PHDR_SIZE
        dec ecx
        jmp .phdr ; loop

.break: ; break point of the phdr loop if found

    ; store that there is a ld.so (only need to know if it's there, not the address)
    mov byte [_base], true

.exit:
    ret

; apply a correction on the different address for all of the thing in the program that need it in pie before using them with a wrong emplacement
pie_reloc: ; nothing

    ; check if ld.so already corrected the addresses (a second time would crash)
    cmp byte [_base], false
    jne .exit

    ; check if there is a dynamic section (otherwise it's not a PIE, the addresses are already the real ones)
    lea rax, [_DYNAMIC] ; _DYNAMIC is 0 if the section doesn't exist since it's defined as weak
    test rax, rax
    jz .exit

    ; get the load address (the ELF header is at the start of the program)
    lea r11, [__ehdr_start]

    ; init the storage registers at 0 (no table = nothing to correct)
    xor edi, edi ; address of the relocation table (in the file)
    xor ecx, ecx ; size of the relocation table

    ; find the relocation table
    .dynamic: ; loop while not at the end
        mov rdx, [rax + DYN_OFFSET_TAG]

        ; check for the end
        cmp rdx, DYN_DT_NULL
        je .break

        ; check if it's one of the wanted value
        cmp rdx, DYN_DT_RELA
        cmove rdi, [rax + DYN_OFFSET_VALUE]
        cmp rdx, DYN_DT_RELASZ
        cmove rcx, [rax + DYN_OFFSET_VALUE]

        ; advance to the next pair
        add rax, DYN_SIZE
        jmp .dynamic ; loop

.break: ; break point of the dynamic loop

    ; get the real start and end of the table
    add rdi, r11 ; start
    add rcx, rdi ; end

    ; correct each address
    .rela: ; loop while not at the end

        ; check for the end
        cmp rdi, rcx
        jae .exit

        ; skip the other types (they need the symbols, not used in a static PIE)
        cmp dword [rdi + RELA_OFFSET_TYPE], RELA_RELATIVE
        jne .next

        ; replace the address in the file by the real one
        mov rdx, [rdi + RELA_OFFSET_WHERE]
        mov rax, [rdi + RELA_OFFSET_ADDEND]
        add rax, r11
        mov [r11 + rdx], rax

    .next: ; advance to the next relocation
        add rdi, RELA_SIZE
        jmp .rela ; loop

.exit:
    ret

; setup the tls 'system'
tls_setup: ; nothing

    ; init the storage registers at 0 (default value in case of failure or missing values)
    xor r8d, r8d   ; ptr of the PHDR data table
    xor r9d, r9d   ; number of element in the PHDR data table
    xor r10d, r10d ; ptr of 16 random bytes from the kernel
    mov rax, [_auxv] ; allow access to the value of the stored ptr and not the address itself in future compute

    ; extract the value needed (at 0 by default if not found)
    .auxv: ; loop while not at the end
        ; extract the type and value from the pair
        mov rdx, [rax + AUXV_TYPE]  ; type (AT)
        mov rsi, [rax + AUXV_VALUE] ; value

        ; check for the end
        cmp rdx, AUXV_AT_NULL ; detect end of the auxv
        je .break

        ; check if it's one of the wanted value (if it's one of the wanted one then extract it)
        cmp rdx, AUXV_AT_PHDR
        cmove r8, rsi
        cmp rdx, AUXV_AT_PHNUM
        cmove r9, rsi
        cmp rdx, AUXV_AT_RANDOM
        cmove r10, rsi

        ; advance to the next pair
        add rax, AUXV_SIZE
        jmp .auxv ; loop

.break: ; break point of the auxv loop

    ; store the future fs (first emplacement)
    lea r11, [tls_block + TLS_SIZE - TCB_SIZE]

    ; extract the value needed (if not found don't init tls variables)
    .phdr: ; loop while not at the end

        ; check for the end
        test r9, r9
        jz .tcb ; no PHDR_PT_TLS, the program has no tls variable (thread_local), only the tcb is needed (thread_data)

        ; if it's the PT_TLS then we can init it (jmp to the tls setup and not directly to the tcb)
        cmp dword [r8], PHDR_PT_TLS ; tag
        je .tls

        ; advance to the next 'case' to check
        add r8, PHDR_SIZE
        dec r9
        jmp .phdr ; loop

.tls: ; tls variables setup (thread_local), copy .tdata -> fs (.tbss is init to 0 so don't need to have there values, only need the space)

    ; get the alignement (thread_local var, the 'biggest' one)
    mov rax, [r8 + PHDR_OFFSET_ALIGN]

    ; check if it's below or equal to TLS_ALIGN (64) -> should be a multiple of 64
    cmp rax, TLS_ALIGN
    ja .error

    ; check if it's a power of 2 (only 1 bit should be at 1) or 0
    lea rcx, [rax - 1] ; on power of 2 all the bits below will be switch to 1
    test rax, rcx ; x & (x - 1) since all the bits are now 1 and the power 0 the result should be 0 with the and
    jnz .error

    ; transform 0 into a 1 for the next steps (same result)
    mov ecx, 1
    test rax, rax
    cmovz rax, rcx

    ; get the total size of the .tdata and .tbss
    mov rdx, [r8 + PHDR_OFFSET_MEMSZ]

    ; round to the next align multiple (or stays the same if it's already on it)
    lea rdx, [rdx + rax - 1] ; go after the next align multiple or stay on the same range if it's equal to one
    neg rax ; inverte the bits
    and rdx, rax ; round down to the align multiple

    ; check if the static storage is too small for the computed data
    cmp rdx, TLS_SIZE - TCB_SIZE ; remove TCB_SIZE ('header') from the TLS_SIZE in the compute
    ja .error

    ; copy the value into the storage (to be replaced in the future by a memcpy)
    mov rdi, r11 ; get the fs
    sub rdi, rdx ; setup the destination (fs - size of tdata+tbss)
    lea rsi, [_start] ; real address (differnet in PIE, otherwhise 0)
    sub rsi, [__ehdr_start + EHDR_OFFSET_ENTRY] ; remove the differncee due to the ELF header to get the real origin
    add rsi, [r8 + PHDR_OFFSET_VADDR]  ; origin of the data to copy
    mov rcx, [r8 + PHDR_OFFSET_FILESZ] ; number of byte to read (only the size of tdata, the tbss data are kept at 0)
    rep movsb

.tcb: ; tcb data setup (thread_data), thread control block

    ; store the fs address
    mov [r11 + TCB_SELF], r11

    ; check if the 16 random bytes (AUXV_AT_RANDOM) from the kernel where found (otherwhise fallback on cpu counter)
    test r10, r10
    jz .fallback

    ; the 16 random bytes exist
    mov rax, [r10] ; get the first 8 of the 16 random bytes
    jmp .canary

.fallback: ; no AUXV_AT_RANDOM (never on Linux >= 2.6.29): weaker canary, but not 0
    rdtsc ; edx:eax
    shl rdx, 32  ; shift the edx part to the top to accept the eax part with or
    or rax, rdx  ; fuse edx & eax
    xor rax, rsp ; add the randomness of the stack address (ASLR)
    mov rcx, GOLDEN_RATIO64 ; odd constant: spreads the low bits to the high ones
    imul rax, rcx

.canary: ; store the canary into the thread_data
    xor al, al ; set the lowest byte to 0 to stop potential read waiting for a NULL
    mov [r11 + TCB_CANARY], rax

    ; setup the fs with the syscall
    mov eax, SYS_ARCH_PRCTL
    mov edi, ARCH_SET_FS
    mov rsi, r11
    syscall

    ; check the syscall
    test rax, rax
    jnz .error

.exit:
    ret

.error: ; error during the tls setup
    xor edi, edi ; default message
    mov esi, FATAL_TLS
    jmp fatal ; never returns (jmp and not a call due to the potential stack missalign and don't need the ret address since it never return)

; (ABI) security function for the canary
__stack_chk_fail: ; terminate the program
    xor edi, edi ; default message
    mov esi, FATAL_STACK_SMASH
    jmp fatal ; jmp, not a call: the stack is damaged

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
