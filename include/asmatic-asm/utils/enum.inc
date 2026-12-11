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
;**  enum.inc
;
;File Description:
;**  enum_new / enum macros: named constants with an auto-incremented value,
;**  a third argument forces the value (the next ones continue from it).
;**************************************************************;

%ifndef ASMATIC_UTILS_ENUM_INC
    %define ASMATIC_UTILS_ENUM_INC

; create an new enum
%macro enum_new 1

    ; security for duplicated enum
    %ifndef _enum_%1_defined

        ; enum itself start from 0
        %define _enum_%1_defined
        %assign _enum_%1_value 0

    ; the enum is already defined
    %else

        ; warning display, a duplicated enum isn't a real problems but the user need to know
        %warning enum %1 is already defined, its values continue from the last one

    %endif
%endmacro

; enum usage with auto increment
%macro enum 2-3

    ; security for unknow enum
    %ifndef _enum_%1_defined
        %error enum %1 is not defined, declare it first
        %exitmacro
    %endif

    ; forced value: the enum counter is set to this
    %if %0 == 3
        %assign _enum_%1_value %3
    %endif

    ; +1 at each new definition
    %2 equ _enum_%1_value
    %assign _enum_%1_value _enum_%1_value + 1

%endmacro

%endif ; ASMATIC_UTILS_ENUM_INC
