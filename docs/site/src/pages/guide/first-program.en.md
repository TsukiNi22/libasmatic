+++
title = "First program"
summary = "Write, link and run a program without libc, in NASM then in C."
section = "guide"
order = 20
keywords = "first program hello world nasm c main nostdlib nostartfiles ld gcc quick start example"
+++

You write `main`, libasmatic brings `_start`: it reads the arguments, calls `main` and ends the process.

## In NASM {#nasm}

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

main: ; rdi = argc, rsi = argv, rdx = envp, rcx = auxv -> exit code
    lea rdi, [text]
    call strlen ; rax = 6

    ; write(stdout, text, 6)
    mov rdx, rax
    mov eax, SYS_WRITE
    mov edi, STDOUT_FILENO
    lea rsi, [text]
    syscall

    xor eax, eax ; exit code 0
    ret

section .note.GNU-stack noalloc noexec nowrite progbits ; no executable stack
```

From a clone of the repository, with the `nasm` and `ld` of `bin/` only:

```bash "Terminal"
mkdir -p build/obj
for f in src/asmatic/*.asm src/asmatic/*/*.asm; do o=${f#src/asmatic/}; bin/nasm -f elf64 -I include/asmatic-asm/ "$f" -o "build/obj/${o//\//_}.o"; done
bin/nasm -f elf64 -I include/asmatic-asm/ main.asm -o main.o
bin/ld -o main main.o build/obj/*.o
./main   # hello
```

## In C {#c}

```c "main.c"
#include <asmatic.h>

static _Thread_local int counter = 40; // its own copy per thread, works without libc

static void bye(void) // run after main
{
    counter++;
}

int main(int argc, char** argv)
{
    (void) argv;
    if (atexit(bye) != ASMATIC_OK)
        panic("atexit is full"); // message on stderr, exit code 3
    counter += argc;
    return counter + (int) strlen("!"); // 40 + 1 argument + 1 = 42
}
```

```bash "Terminal"
gcc -static -nostdlib -nostartfiles -fno-pie main.c -lasmatic -o main
./main; echo $?   # 42
```

| Option | Why |
|---|---|
| `-nostartfiles` | Without it gcc keeps the `_start` of the libc, silently |
| `-nostdlib` | No libc, no libgcc |
| `-static -fno-pie` | No dynamic loader, fixed address. [A PIE works too](page:faq#pie) |

> [!TIP]
> `-fstack-protector-all` works too: a buffer overflow ends the program with the [code 4](page:tls#canary).

## When it goes wrong {#wrong}

The library writes the reason on stderr and ends the program:

```text "stderr"
[FATAL] stack smashing detected
Program terminated without proper cleanup (sorry about that ._.)
```

The exit code tells the cause, see [the codes](page:exception#codes).

Next: [link it with CMake](page:usage).
