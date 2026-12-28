+++
title = "FAQ"
summary = "The usual problems: _start of the libc used instead, PIE, exit codes 3, 4 and 5."
section = "resources"
order = 40
keywords = "faq problem crt1.o nostartfiles pie segfault exit code 3 4 5 windows arm macos threads printf malloc"
+++

## My program still uses the libc _start {#crt1}

gcc links `crt1.o` first, without any message. Add `-nostartfiles`, see [First program](page:first-program#c).

## Can the program be a PIE? {#pie}

With a dynamic loader, yes. In a static PIE, no: nothing corrects the addresses of the init and fini arrays, so constructors and destructors crash. Use `-static -fno-pie`.

## What does my exit code mean? {#exit-code}

With a `[FATAL]` line on stderr, see [the codes](page:exception#codes). The usual ones:

| Code | Cause |
|---|---|
| 3 | `panic`, or an exit function called [too late](page:program-flow#guard) |
| 4 | [Buffer overflow](page:tls#canary) on the stack |
| 5 | More than [4032 bytes](page:tls#limits) of `thread_local` |

## Where are printf and malloc? {#printf}

They don't exist yet: the library holds what the [reference](page:overview#groups) lists. Use the [system calls](page:includes#system-call) directly, or `asmatic::pruned` next to a libc.

## Windows, macOS, ARM? {#platforms}

No: x86-64 Linux only (System V ABI, ELF64).
