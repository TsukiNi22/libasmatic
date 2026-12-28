+++
title = "Use the library"
summary = "Link libasmatic with CMake, include its .inc files and its header, choose the sections."
section = "guide"
order = 30
keywords = "cmake find_package target_link_libraries include header asmatic.h sections define _String _Array _Start _Exception"
+++

## CMake {#cmake}

```cmake "CMakeLists.txt"
find_package(asmatic 0.11.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE asmatic::asmatic)
target_link_options(my_target PRIVATE -static -nostdlib -nostartfiles)
```

To keep the `_start` of the libc, link `asmatic::pruned` instead and drop the last line. **Never link both**: they hold the same symbols.

| Build type | `asmatic::asmatic` | `asmatic::pruned` |
|---|---|---|
| `Optimized` | `libasmatic.a` | `libasmatic-pruned.a` |
| `Debug` | `libasmatic_debug.a` | `libasmatic_debug-pruned.a` |
| `Asan` | `libasmatic_asan.a` | `libasmatic_asan-pruned.a` |

## From NASM {#nasm}

CMake gives the two include folders to NASM. By hand, give both: some `.inc` files include another one.

```nasm "NASM"
; -I <prefix>/include -I <prefix>/include/asmatic-asm
%include "asmatic-asm/exception/define.inc" ; OK, KO
%include "asmatic-asm/system/call.inc"      ; SYS_*

extern strlen
```

Every name is on [Include files](page:includes).

## From C and C++ {#c}

```c "C / C++"
#define _String       // optional: this section only
#include <asmatic.h>
```

| Define | Functions |
|---|---|
| none | Everything |
| `_Start` | [Start and exit](page:start) |
| `_String` | [Strings](page:string) |
| `_Array` | [Arrays](page:array) |
| `_Exception` | [Fatal errors](page:exception) |

The defines are removed at the end of `asmatic.h`: include it again with another one to add a section.

> [!NOTE]
> The functions keep the names of the C standard, `strlen` for example: they replace the ones of the libc.
