+++
title = "Start and exit"
summary = "exit, exit0 to exit3, _exit, atexit, stack_smashed and the globals set by _start."
section = "reference"
order = 10
keywords = "start exit exit0 exit1 exit2 exit3 _exit atexit __stack_chk_fail stack_smashed _argc _argv _environ _auxv"
+++

Header `asmatic/start.h`, define `_Start`. Not in the [pruned library](page:overview#two-libraries).

## Exit {#exit}

| Function | Registers | Effect |
|---|---|---|
| `void exit(int code)` | `rdi` | atexit functions, destructors, then the end |
| `void _exit(int code)` | `rdi` | The end at once |
| `void exit0(void)` | - | Jumps before the constructors |
| `void exit1(void)` | - | Jumps before `main` |
| `void exit2(void)` | - | Jumps after the atexit functions |
| `void exit3(void)` | - | Jumps after the destructors |

None of them returns. Only the low byte of the exit code is kept: `exit(256)` gives 0. The steps they skip are in [Life of a program](page:program-flow#jump).

## atexit {#atexit}

```c "C"
int atexit(void (*function)(void));
```

Registers a function run after `main` or `exit`, last registered first, 32 at most. Returns `OK`, or `KO` when `function` is `NULL` or the table is full. [Panics](page:exception) once these functions have started.

## Stack canary {#canary}

| Function | Called by |
|---|---|
| `__stack_chk_fail` | The code gcc and clang add with `-fstack-protector*` |
| `stack_smashed` | `_canary_fini`, or you: same function, clearer name |

Both end the program with `FATAL_STACK_SMASH`, exit code 4. See [the canary](page:tls#canary).

## Globals {#globals}

| Name | C type | Content |
|---|---|---|
| `_argc` | `long` | Number of arguments |
| `_argv` | `char**` | Arguments, ended by `NULL` |
| `_environ` | `char**` | Environment, ended by `NULL` |
| `_auxv` | `unsigned long*` | Auxiliary vector: pairs (type, value), see [`AUXV_*`](page:includes#system-args) |

They are set before the constructors: any function can read them.
