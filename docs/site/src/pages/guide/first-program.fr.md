+++
title = "Premier programme"
summary = "Écrire, lier et lancer un programme sans libc, en NASM puis en C."
keywords = "premier programme hello world nasm c main nostdlib nostartfiles ld gcc démarrage rapide exemple"
+++

Vous écrivez `main`, libasmatic apporte `_start` : il lit les arguments, appelle `main` et termine le processus.

## En NASM {#nasm}

```nasm "main.asm"
%include "system/call.inc"
%include "system/define.inc"
%include "utils/ascii.inc"

default rel

section .rodata
    text: db "hello", ASCII_LF, ASCII_NULL

section .text
    global main
    extern strlen

main: ; rdi = argc, rsi = argv, rdx = envp, rcx = auxv -> code de sortie
    lea rdi, [text]
    call strlen ; rax = 6

    ; write(stdout, text, 6)
    mov rdx, rax
    mov eax, SYS_WRITE
    mov edi, STDOUT_FILENO
    lea rsi, [text]
    syscall

    xor eax, eax ; code de sortie 0
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; pas de pile exécutable
```

Depuis un clone du dépôt, avec seulement `nasm` et `ld` de `bin/` :

```bash "Terminal"
mkdir -p build/obj
for f in src/asmatic/*.asm src/asmatic/*/*.asm; do o=${f#src/asmatic/}; bin/nasm -f elf64 -I include/asmatic-asm/ "$f" -o "build/obj/${o//\//_}.o"; done
bin/nasm -f elf64 -I include/asmatic-asm/ main.asm -o main.o
bin/ld -o main main.o build/obj/*.o
./main   # hello
```

## En C {#c}

```c "main.c"
#include <asmatic.h>

static _Thread_local int counter = 40; // une copie par thread, marche sans libc

static void bye(void) // lancée après main
{
    counter++;
}

int main(int argc, char** argv)
{
    (void) argv;
    if (atexit(bye) != ASMATIC_OK)
        panic("atexit is full"); // message sur stderr, code de sortie 3
    counter += argc;
    return counter + (int) strlen("!"); // 40 + 1 argument + 1 = 42
}
```

```bash "Terminal"
gcc -static -nostdlib -nostartfiles -fno-pie main.c -lasmatic -o main
./main; echo $?   # 42
```

| Option | Pourquoi |
|---|---|
| `-nostartfiles` | Sans elle gcc garde le `_start` de la libc, sans rien dire |
| `-nostdlib` | Ni libc, ni libgcc |
| `-static -fno-pie` | Pas de chargeur dynamique : [le programme ne doit pas être un PIE](page:faq#pie) |

> [!TIP]
> `-fstack-protector-all` marche aussi : un débordement de tampon termine le programme avec le [code 4](page:tls#canary).

## Quand ça se passe mal {#wrong}

La bibliothèque écrit la raison sur stderr et termine le programme :

```text "stderr"
[FATAL] stack smashing detected
Program terminated without proper cleanup (sorry about that ._.)
```

Le code de sortie donne la cause, voir [les codes](page:exception#codes).

Ensuite : [la lier avec CMake](page:usage).
