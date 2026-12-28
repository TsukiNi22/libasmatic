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
;**  28/12/2026 by Tsukini
;
;File Name:
;**  fatal.asm
;
;File Description:
;**  fatal / panic / terminate: end the whole program (exit_group) with an optional message,
;**  without the exception handler (it can't be used or makes no sense any more).
;**************************************************************;

%include "exception/fatal.inc"
%include "system/define.inc"
%include "system/call.inc"
%include "utils/ascii.inc"
%include "utils/define.inc"

default rel

section .rodata align=NATIVE_SIZE
    _ascii_lf: db ASCII_LF

    ; fatal's encapsulation message
    _fatal_prefix: db "[FATAL] "
    _fatal_prefix_size equ $ - _fatal_prefix
    _fatal_suffix: db "Program terminated without proper cleanup ("
    _fatal_suffix_size equ $ - _fatal_suffix
    _fatal_suffix_ending: db ")", ASCII_LF
    _fatal_suffix_ending_size equ $ - _fatal_suffix_ending

    ; fatal's endings suffix (NULL terminated)
    _fatal_suffix_ending_break:   db "maybe it's time to take a break ._.",             ASCII_NULL
    _fatal_suffix_ending_coffee:  db "time for a coffee break? ._.",                    ASCII_NULL
    _fatal_suffix_ending_sleep:   db "go get some sleep, it can wait ._.",              ASCII_NULL
    _fatal_suffix_ending_what:    db "what did you even do? O_o",                       ASCII_NULL
    _fatal_suffix_ending_careful: db "be more careful next time ._.",                   ASCII_NULL
    _fatal_suffix_ending_sorry:   db "sorry about that ._.",                            ASCII_NULL
    _fatal_suffix_ending_worked:  db "it worked on my machine ._.",                     ASCII_NULL
    _fatal_suffix_ending_fine:    db "this is fine ^_^",                                ASCII_NULL
    _fatal_suffix_ending_blame:   db "don't look at me, I just print the message ._.",  ASCII_NULL
    _fatal_suffix_ending_feature: db "it's not a bug, it's a feature >_<",              ASCII_NULL
    _fatal_suffix_ending_goodbye: db "so long, and thanks for all the bytes ;_;",       ASCII_NULL
    _fatal_suffix_ending_tried:   db "at least you tried ._.",                          ASCII_NULL
    _fatal_suffix_ending_again:   db "have you tried turning it off and on again? ^_^", ASCII_NULL
    _fatal_suffix_ending_gdb:     db "gdb is waiting for you ^_^",                      ASCII_NULL
    _fatal_suffix_ending_late:    db "it was already too late ._.",                     ASCII_NULL
    _fatal_suffix_ending_dark:    db "something dark happened here O_o",                ASCII_NULL

    ; setup fatal's endings suffix table
    align WORD_SIZE
    _fatal_suffix_endings:
        dw _fatal_suffix_ending_break   - _fatal_suffix_endings
        dw _fatal_suffix_ending_coffee  - _fatal_suffix_endings
        dw _fatal_suffix_ending_sleep   - _fatal_suffix_endings
        dw _fatal_suffix_ending_what    - _fatal_suffix_endings
        dw _fatal_suffix_ending_careful - _fatal_suffix_endings
        dw _fatal_suffix_ending_sorry   - _fatal_suffix_endings
        dw _fatal_suffix_ending_worked  - _fatal_suffix_endings
        dw _fatal_suffix_ending_fine    - _fatal_suffix_endings
        dw _fatal_suffix_ending_blame   - _fatal_suffix_endings
        dw _fatal_suffix_ending_feature - _fatal_suffix_endings
        dw _fatal_suffix_ending_goodbye - _fatal_suffix_endings
        dw _fatal_suffix_ending_tried   - _fatal_suffix_endings
        dw _fatal_suffix_ending_again   - _fatal_suffix_endings
        dw _fatal_suffix_ending_gdb     - _fatal_suffix_endings
        dw _fatal_suffix_ending_late    - _fatal_suffix_endings
        dw _fatal_suffix_ending_dark    - _fatal_suffix_endings
    _fatal_suffix_endings_count equ ($ - _fatal_suffix_endings) / WORD_SIZE ; power of 2: and reg, count - 1 gives a valid index

    ; fatal's error default message (NULL terminated)
    _fatal_raw:         db "no information given",                        ASCII_LF, ASCII_NULL
    _fatal_bad_code:    db "invalid fatal code given",                    ASCII_LF, ASCII_NULL
    _fatal_panic:       db "panic without a message",                     ASCII_LF, ASCII_NULL
    _fatal_stack_smash: db "stack smashing detected",                     ASCII_LF, ASCII_NULL
    _fatal_tls:         db "thread local storage setup failed",           ASCII_LF, ASCII_NULL
    _fatal_nested:      db "exception raised while handling another one", ASCII_LF, ASCII_NULL
    _fatal_assert:      db "assertion failed",                            ASCII_LF, ASCII_NULL
    _fatal_unreachable: db "unreachable code reached",                    ASCII_LF, ASCII_NULL

    ; setup fatal's default messages table
    align WORD_SIZE
    _fatal_messages:
        dw _fatal_raw         - _fatal_messages
        dw _fatal_bad_code    - _fatal_messages
        dw _fatal_panic       - _fatal_messages
        dw _fatal_stack_smash - _fatal_messages
        dw _fatal_tls         - _fatal_messages
        dw _fatal_nested      - _fatal_messages
        dw _fatal_assert      - _fatal_messages
        dw _fatal_unreachable - _fatal_messages
    _fatal_messages_end: ; only used for the assert

; assert of the _fatal_messages table for potential missing code
%if (_fatal_messages_end - _fatal_messages) / WORD_SIZE != FATAL_UNREACHABLE - FATAL_RAW + 1
    %error "_fatal_messages: one message per FATAL_* code is needed"
%endif

section .text
    ; interrupt the whole execution (with or without an interruption message)
    global panic:function     ; (encapsulation of fatal with FATAL_PANIC) the one if not the only function that use the code FATAL_PANIC
    global fatal:function     ; display a custom or default message and terminate the program
    global terminate:function ; just kill/exit the program (exit_group)
    terminate equ fatal.terminate

panic: ; rdi = message_ptr (must be NULL terminated) -> rdi == NULL then the default message is displayed
    ; xstyle: ignore-next ASM-FALLTHROUGH (falls into fatal on purpose)
    mov rsi, FATAL_PANIC ; panic code setup
    ; fallthrough no need to use a jmp or a call to fatal (under) and use cpu time

fatal: ; rdi = message_ptr (must be NULL terminated) -> rdi == NULL then the default message is displayed, rsi = code (FATAL_RAW <= code <= FATAL_UNREACHABLE)

    mov rbx, FATAL_BAD_CODE ; set default fatal code (in case of invalid code)

    ; store the message ptr
    mov r12, rdi ; fatal will terminate the program so the values saving doesn't matter anymore

    ; check the code value limits (int: only esi is guaranteed by the caller)
    cmp esi, FATAL_RAW
    jb .skip1
    cmp esi, FATAL_UNREACHABLE
    ja .skip1

    mov ebx, esi ; set the true fatal code (if valid)

.skip1: ; used when the code is invalid (keep the FATAL_BAD_CODE value)

    ; display prefix message
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    lea rsi, [_fatal_prefix] ; buf
    mov rdx, _fatal_prefix_size ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

    ; check if there is a custom message to display
    test r12, r12
    jnz .custom ; != NULL -> skip over the default message setup

    ; set the default message as the displayed one
    lea r11, [_fatal_messages]
    movsx r12, word [r11 + (rbx - FATAL_RAW) * WORD_SIZE] ; table of dw
    add r12, r11

.custom: ; skip the default message setup if there is none (use the default message)

    ; get the size (can't use the 'call' instruction due to the situation)
    or r10, -1 ; index
    .loop:
        inc r10 ; inc index

        ; check for the null termination
        cmp byte [r12 + r10], ASCII_NULL
        jne .loop

    ; display message
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    mov rsi, r12 ; buf
    mov rdx, r10 ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

    ; ensure ASCII_LF at the end of the message
    test r10, r10 ; check the size
    jz .skip2
    cmp [r12 + r10 - 1], ASCII_LF ; check for the ASCII_LF
    je .skip3

.skip2: ; skip over the ASCII_LF check since the string is empty

    ; write ASCII_LF
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    lea rsi, [_ascii_lf] ; buf
    mov rdx, 1 ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

.skip3: ; skip over the ASCII_LF writing

    ; display suffix message
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    lea rsi, [_fatal_suffix] ; buf
    mov rdx, _fatal_suffix_size ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

    ; select 'random' ending content
    rdtsc ; eax = low bits of the cpu counter
    shr eax, 8 ; skip the lowest bits (counter some cpu that advance on defined 'higher' step)
    and eax, _fatal_suffix_endings_count - 1 ; get the index by limiting/cutting to the table size
    lea r11, [_fatal_suffix_endings]
    movsx r12, word [r11 + rax * WORD_SIZE]
    add r12, r11

    ; get the size (can't use the 'call' instruction due to the situation)
    or r10, -1 ; index
    .loop2:
        inc r10 ; inc index

        ; check for the null termination
        cmp byte [r12 + r10], ASCII_NULL
        jne .loop2

    ; display suffix ending 'random' content message
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    mov rsi, r12 ; buf
    mov rdx, r10 ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

    ; display suffix ending message
    mov eax, SYS_WRITE
    mov edi, STDERR_FILENO ; fd
    lea rsi, [_fatal_suffix_ending] ; buf
    mov rdx, _fatal_suffix_ending_size ; size
    syscall ; ignore if the syscall failed, already in a falling scenario

    ; setup the exit code before terminate
    movzx edi, bl ; only the 8 lower bits are used (for security reset all the other bits to 0)

.terminate: ; rdi = code

    ; terminate the program
    mov eax, SYS_EXIT_GROUP
    syscall

    ; if this is reach idk how and why, something dark is happening here O_o
    ud2 ; should never be able to execute that instruction

section .note.GNU-stack noalloc noexec nowrite progbits ; only for compatibility with other language/gcc/ect...
