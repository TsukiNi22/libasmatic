+++
title = "thread_local and stack canary"
summary = "How _start sets fs, where the thread_local variables are, how the canary detects a buffer overflow."
section = "concepts"
order = 30
keywords = "tls thread local storage thread_local fs tcb tdata tbss arch_prctl PT_TLS canary stack protector overflow AT_RANDOM FATAL_TLS"
+++

The compiler reads `thread_local` variables and the stack canary through the `fs` register. The kernel starts a program with `fs` at 0: `_start` gives it a block before any other function runs.

## The block {#block}

```text "tls_block (4096)"
low address                                          high address
|  free  |  .tdata (copied)  |  .tbss (zeros)  |  TCB (64 bytes) |
                                               ^
                                               fs
```

| Address | Content |
|---|---|
| below `fs` | The `thread_local` variables: `.tdata` has initial values, `.tbss` is at 0 |
| `fs:0` | Address of the block itself, asked by the ABI |
| `fs:0x28` | The canary |

`_start` finds the size and the initial values in the program header `PT_TLS`, then sets `fs` with the system call `arch_prctl(ARCH_SET_FS)`.

## Limits {#limits}

| Limit | Value |
|---|---|
| All the `thread_local` variables together | 4032 bytes (`TLS_SIZE - TCB_SIZE`) |
| Alignment of a variable | 64 (`TLS_ALIGN`) |

Over a limit, the program ends before `main` with `FATAL_TLS`, exit code 5.

> [!NOTE]
> This block is the one of the main thread. libasmatic does not create threads.

## Canary {#canary}

A canary is a secret number put on the stack at the entry of a function and checked before its `ret`. An overflow that reaches the return address changes it first: `stack_smashed` ends the program with the exit code 4.

- It is different at each start: 8 of the random bytes the kernel gives (`AT_RANDOM`).
- Without them, it comes from the cpu counter and the stack address.
- Its lowest byte is 0, which stops a string copy or read.

In C, `-fstack-protector`, `-strong` or `-all` adds it. In NASM:

```nasm "NASM"
%include "system/canary.inc"
extern stack_smashed

copy:
    _canary_init ; before anything else on the stack
    ; the function
    _canary_fini ; rsp restored first, changes r11
    ret
```
