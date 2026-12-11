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
;**  08/12/2026 by Tsukini
;
;File Name:
;**  define.inc
;
;File Description:
;**  Common return codes of the library: OK (0) and KO (-1).
;**************************************************************;

%ifndef ASMATIC_EXCEPTION_DEFINE_INC
    %define ASMATIC_EXCEPTION_DEFINE_INC

OK equ 0
KO equ -1 ; should always be at -1 (a promise), otherwise create anoter KO_* for specefic field of application

%endif ; ASMATIC_EXCEPTION_DEFINE_INC
