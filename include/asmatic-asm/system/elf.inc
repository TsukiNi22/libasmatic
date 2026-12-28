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
;**  elf.inc
;
;File Description:
;**  Layout of an ELF file (executable), same values as elf.h.
;**************************************************************;

%ifndef ASMATIC_SYSTEM_ELF_INC
    %define ASMATIC_SYSTEM_ELF_INC

; ELF header (__ehdr_start = start of it, defined by the linker)
EHDR_OFFSET_TYPE  equ 16 ; offset of the type of the file (EHDR_ET_*)
EHDR_OFFSET_ENTRY equ 24 ; offset of the address of _start (in the file, not the real one in a PIE)
EHDR_OFFSET_PHOFF equ 32 ; offset of the offset of the first program header (from the start of the ELF header)
EHDR_OFFSET_PHNUM equ 56 ; offset of the number of program headers (2 bytes)
EHDR_ET_DYN       equ 3  ; type of a PIE (or a .so)

; program header (AUXV_AT_PHDR = ptr to the first one)
PHDR_PT_INTERP     equ 3  ; type of the interp header (path of ld.so, only in a program linked with it)
PHDR_PT_TLS        equ 7  ; type of the tls header (.tdata + .tbss)
PHDR_SIZE          equ 56 ; size of one program header
PHDR_OFFSET_VADDR  equ 16 ; offset of the address of .tdata
PHDR_OFFSET_FILESZ equ 32 ; offset of the size of .tdata (to copy)
PHDR_OFFSET_MEMSZ  equ 40 ; offset of the size of .tdata + .tbss (to reserve)
PHDR_OFFSET_ALIGN  equ 48 ; offset of the alignment of the tls variables

; dynamic section (_DYNAMIC): pairs (tag, value)
DYN_SIZE         equ 16 ; size of one pair
DYN_OFFSET_TAG   equ 0  ; offset of the tag (DYN_DT_*)
DYN_OFFSET_VALUE equ 8  ; offset of the value
DYN_DT_NULL      equ 0  ; end of the section
DYN_DT_RELA      equ 7  ; address of the relocation table (in the file)
DYN_DT_RELASZ    equ 8  ; size of the relocation table (in bytes)

; relocation: one address to correct
RELA_SIZE          equ 24 ; size of one relocation
RELA_OFFSET_WHERE  equ 0  ; offset of the place to correct (address in the file)
RELA_OFFSET_TYPE   equ 8  ; offset of the type
RELA_OFFSET_ADDEND equ 16 ; offset of the value to correct (address in the file)
RELA_RELATIVE      equ 8  ; type: load address + addend

%endif ; ASMATIC_SYSTEM_ELF_INC
