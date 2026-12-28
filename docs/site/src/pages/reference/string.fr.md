+++
title = "Chaînes"
summary = "strlen : la longueur d'une chaîne C."
keywords = "chaîne string strlen longueur"
+++

En-tête `asmatic/string/len.h`, define `_String`.

## strlen {#strlen}

| Prototype | Registres | Résultat |
|---|---|---|
| `size_t strlen(const char* str)` | `rdi` | Octets avant le 0 final, `KO` (`SIZE_MAX`) si `str` est `NULL` |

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
