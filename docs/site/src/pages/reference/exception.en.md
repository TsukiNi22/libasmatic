+++
title = "Fatal errors"
summary = "fatal, panic and terminate end the program at once, with a message and an exit code."
section = "reference"
order = 40
keywords = "fatal panic terminate exit code FATAL_RAW FATAL_BAD_CODE FATAL_PANIC FATAL_STACK_SMASH FATAL_TLS FATAL_NESTED FATAL_ASSERT FATAL_UNREACHABLE message stderr"
+++

Header `asmatic/exception/fatal.h`, define `_Exception`. Also in the pruned library.

## Functions {#functions}

| Prototype | Registers | Effect |
|---|---|---|
| `void fatal(const char* message, int code)` | `rdi`, `rsi` | Message on stderr, then the end with `code` |
| `void panic(const char* message)` | `rdi` | `fatal(message, FATAL_PANIC)` |
| `void terminate(int code)` | `rdi` | The end with the low byte of `code`, no message |

None of them returns. No atexit function and no destructor runs. With a `NULL` message, `fatal` writes the default one of the code.

```c "C"
panic("out of memory"); // exit code 3
```

```text "stderr"
[FATAL] out of memory
Program terminated without proper cleanup (what did you even do? O_o)
```

The text between the parentheses is random, one of 16: don't compare it in a test.

## Codes {#codes}

The code is also the exit code of the program.

| Code | Name | Cause | Default message |
|---|---|---|---|
| 1 | `FATAL_RAW` | No particular reason | `no information given` |
| 2 | `FATAL_BAD_CODE` | Unknown code given to `fatal` | `invalid fatal code given` |
| 3 | `FATAL_PANIC` | `panic`, by the program or the library | `panic without a message` |
| 4 | `FATAL_STACK_SMASH` | A [canary](page:tls#canary) changed | `stack smashing detected` |
| 5 | `FATAL_TLS` | Too much [`thread_local`](page:tls#limits) | `thread local storage setup failed` |
| 6 | `FATAL_NESTED` | Not used by the library yet | `exception raised while handling another one` |
| 7 | `FATAL_ASSERT` | Not used by the library yet | `assertion failed` |
| 8 | `FATAL_UNREACHABLE` | Code that must never run was reached | `unreachable code reached` |

Any other code given to `fatal` becomes `FATAL_BAD_CODE`.
