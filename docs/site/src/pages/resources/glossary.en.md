+++
title = "Glossary"
summary = "The words of this documentation, in one sentence each."
section = "resources"
order = 50
keywords = "glossary words definition abi auxv tcb tls pie elf libc"
+++

## Words {#words}

| Word | Meaning |
|---|---|
| ABI | The rules two compiled codes follow to call each other |
| auxv | Auxiliary vector: facts the kernel gives to the program at its start |
| Canary | Secret number on the stack, checked to detect an overflow |
| ELF | The format of the programs and libraries on Linux |
| `fs` | Register that points to the data of the current thread |
| libc | The usual C library, which libasmatic replaces |
| PIE | Program that can be loaded at any address |
| Pruned | The library without `_start` |
| `_start` | The first code of a program, before `main` |
| TCB | Thread control block: what `fs` points to |
| TLS | Thread local storage: the `thread_local` variables |
