+++
title = "Errors"
summary = "The two kinds of errors: a return code when the caller can react, the end of the program when it can't."
section = "concepts"
order = 40
keywords = "errors return code OK KO -1 fatal panic terminate exit code NULL"
+++

## Two kinds {#kinds}

| Kind | What happens | Example |
|---|---|---|
| Return code | The function returns `KO` (-1), the program goes on | `arraylen(NULL, 4)` |
| Fatal | Message on stderr, then the program ends at once | A changed canary |

## Return codes {#codes}

`OK` is 0 and `KO` is -1, always. In C, `ASMATIC_OK` and `ASMATIC_KO` always exist; the short names only when they are free.

> [!WARNING]
> `strlen` returns a `size_t`: its `KO` is read as `SIZE_MAX`.

## Fatal errors {#fatal}

[`fatal`, `panic` and `terminate`](page:exception) run no atexit function and no destructor: the state of the program can't be trusted any more. To leave normally with an error code, use [`exit`](page:start#exit).
