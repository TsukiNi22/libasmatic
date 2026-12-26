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
;**  26/12/2026 by Tsukini
;
;File Name:
;**  fatal.inc
;
;File Description:
;**  Fatal exit codes (FATAL_*): the program is ended by fatal / panic / terminate,
;**  without the exception handler.
;**************************************************************;

%ifndef ASMATIC_EXCEPTION_FATAL_INC
    %define ASMATIC_EXCEPTION_FATAL_INC

%include "utils/enum.inc"

; raw error code (not the same on the exception handler), an exit_group or exit syscall/equivalent is called when code like this are raised
; generaly called by the lib itself or when the exception handler can't be used or makes no sense anymore, the message is written on stderr before
enum_new FATAL_CODE
enum FATAL_CODE, FATAL_RAW, 1       ; no particular reason: only the message explains it (NULL: "no information given")
enum FATAL_CODE, FATAL_BAD_CODE     ; invalid code given to the fatal call
enum FATAL_CODE, FATAL_PANIC        ; panic(message) called by the program or the library
enum FATAL_CODE, FATAL_STACK_SMASH  ; __stack_chk_fail: a canary changed, the stack is corrupted
enum FATAL_CODE, FATAL_TLS          ; TLS setup failed: no thread pointer, so no exception (it is a tls variable)
enum FATAL_CODE, FATAL_NESTED       ; exception raised while one is being handled (the handler failed)
enum FATAL_CODE, FATAL_ASSERT       ; assertion failed (future assert macro: a bug, not an error)
enum FATAL_CODE, FATAL_UNREACHABLE  ; code that must never run was reached (after exit_group, ...)

%endif ; ASMATIC_EXCEPTION_FATAL_INC
