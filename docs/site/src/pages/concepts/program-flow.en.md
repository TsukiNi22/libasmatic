+++
title = "Life of a program"
summary = "What _start does from the kernel to exit_group, and where each exit function jumps."
section = "concepts"
order = 20
keywords = "_start main exit atexit preinit init fini constructor destructor exit_group steps order flow"
+++

## The steps {#steps}

| Step | What runs | Order |
|---|---|---|
| 1. Setup | Globals (`_argc`, `_argv`, `_environ`, `_auxv`), the addresses of a [static PIE](page:faq#pie), then `fs` ([TLS and canary](page:tls)) | - |
| 2. preinit | `.preinit_array` (already done by `ld.so` in a `-pie` program) | first to last |
| 3. init | `.init_array`: the C / C++ constructors | first to last |
| 4. main | `main(argc, argv, envp, auxv)` | - |
| 5. atexit | Functions given to [`atexit`](page:start#atexit) | last registered first |
| 6. fini | `.fini_array`: the destructors | last to first |
| 7. End | `exit_group` with the exit code | - |

The preinit and init functions also receive `argc`, `argv`, `envp` and `auxv`.

## Jump to a step {#jump}

Each exit function enters this list at one step, from any function, as long as [this step has not started](#guard). The next steps then run normally.

| Function | Next step | Skipped |
|---|---|---|
| `exit0()` | 3. init | the rest of preinit |
| `exit1()` | 4. main | the rest of preinit and init |
| `exit(code)` | 5. atexit | the rest of main |
| `exit2()` | 6. fini | atexit |
| `exit3()` | 7. end | atexit and fini |
| `_exit(code)` | 7. end | atexit and fini |

## A step never runs twice {#guard}

`exit`, `exit0`, `exit1`, `exit2` and `atexit` [panic](page:exception) when their step has already started. For example, `exit` called by an atexit function:

```text "stderr, exit code 3"
[FATAL] exit called during or after prefini
Program terminated without proper cleanup (don't look at me, I just print the message ._.)
```

"prefini" is the name of the atexit step in the messages. To leave from an atexit function or a destructor, use `exit3` or `_exit`.
