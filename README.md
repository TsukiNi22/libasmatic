# libasmatic (minimal)

Strict minimum of libasmatic: `.asm` sources, `.inc` files, static `nasm` and `ld`.
Needs only an x86-64 Linux kernel and a shell: no package, no `.so`, no CMake.

> [!TIP]
> Headers, CMake, tests and docs: branch [`main`](https://github.com/TsukiNi22/libasmatic/tree/main).

## Build

```bash
for f in src/asmatic/*.asm src/asmatic/*/*.asm; do bin/nasm -f elf64 -I include/asmatic-asm/ "$f"; done   # each .o next to its .asm
bin/nasm -f elf64 -I include/asmatic-asm/ main.asm                                                       # your program (main.o)
bin/ld -o main main.o src/asmatic/*.o src/asmatic/*/*.o                                                   # static executable, no loader
```

`main.asm` defines `main`; `_start` (in `src/asmatic/start.asm`) calls it and exits with its return value:

```nasm
default rel
%include "utils/define.inc"         ; found through -I include/asmatic-asm/
extern strlen
global main

section .rodata
    msg: db "hello", 0

section .text
main:
    lea rdi, [msg]
    call strlen                     ; rax = 5
    ret                             ; exit status 5
```

## Content

| Path | Content |
| ---- | ------- |
| `bin/` | Static `nasm` `3.02`, `ld` `2.46.1` ([details](bin/README.md)) |
| `src/asmatic/**/*.asm` | `_start`, `exit*`, `strlen`, `arraylen`, `call_array*` |
| `include/asmatic-asm/**/*.inc` | `SYS_*` numbers, sizes, limits, `enum`, stack macros |

## License

[MIT](LICENSE); the binaries of `bin/` keep their own licenses ([bin/licenses](bin/licenses)).
