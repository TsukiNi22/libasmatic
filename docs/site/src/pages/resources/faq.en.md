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

Yes, with or without a dynamic loader:

| Link | Who corrects the addresses |
|---|---|
| `-static -fno-pie` | Nobody: the program is always loaded at the same address |
| `-static-pie` | `_start` |
| `-pie` | `ld.so`, which also runs the preinit array |

> [!NOTE]
> Up to v0.10.0-pre, constructors and destructors crash in a static PIE: use `-static -fno-pie`.

`_start` does not read the packed relocations: don't link a static PIE with `-z pack-relative-relocs`.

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
