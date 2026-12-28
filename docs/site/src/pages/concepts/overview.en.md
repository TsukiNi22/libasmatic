+++
title = "Overview"
summary = "What libasmatic is made of, the two libraries, the calling convention every function follows."
section = "concepts"
order = 10
keywords = "architecture groups calling convention abi system v registers pruned pie default rel stack alignment"
+++

libasmatic replaces the libc in a static program: the start of the program and the functions, written in NASM.

## Groups {#groups}

| Group | Functions |
|---|---|
| [`start`](page:start) | `_start`, `exit`, `atexit`, `stack_smashed`... |
| [`string`](page:string) | `strlen` |
| [`array`](page:array) | `arraylen`, `call_array`... |
| [`exception`](page:exception) | `fatal`, `panic`, `terminate` |

## Two libraries {#two-libraries}

| Library | CMake target | Use it when |
|---|---|---|
| `libasmatic.a` | `asmatic::asmatic` | The program has no libc: libasmatic starts it |
| `libasmatic-pruned.a` | `asmatic::pruned` | The libc starts the program, only the functions are wanted |

The pruned one has no `_start`, no `exit*`, no `atexit`, no `stack_smashed` and no global. **Link one of them, never both.**

## Calling convention {#convention}

Every function follows the System V ABI (Linux x86-64), so C can call it directly.

| What | Where |
|---|---|
| Arguments | `rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9`, then the stack |
| Result | `rax` |
| Preserved | `rbx`, `rbp`, `r12` to `r15` |
| Stack | `rsp` is a multiple of 16 before each `call` |

[`salign` and `salignz`](page:includes#utils-macro) align the stack in NASM.

## Position independent {#position}

Every address is computed from the current instruction (`default rel`): the library links into a normal executable and into a PIE. Its limit without a dynamic loader is in the [FAQ](page:faq#pie).
