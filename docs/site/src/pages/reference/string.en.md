+++
title = "Strings"
summary = "strlen: the length of a C string."
section = "reference"
order = 20
keywords = "string strlen length chaine"
+++

Header `asmatic/string/len.h`, define `_String`.

## strlen {#strlen}

| Prototype | Registers | Result |
|---|---|---|
| `size_t strlen(const char* str)` | `rdi` | Bytes before the ending 0, `KO` (`SIZE_MAX`) when `str` is `NULL` |

```c "C"
#define _String
#include <asmatic.h>

size_t length = strlen("hello"); // 5
```

```nasm "NASM"
extern strlen

    lea rdi, [text]
    call strlen ; rax = 5
```
