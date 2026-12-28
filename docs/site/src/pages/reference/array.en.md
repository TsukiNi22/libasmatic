+++
title = "Arrays"
summary = "arraylen counts the items of an array, call_array and its variants call an array of functions."
section = "reference"
order = 30
keywords = "array arraylen call_array call_rarray call_array_ call_rarray_ call_array2_ call_rarray2_ function pointers"
+++

Headers `asmatic/array/len.h`, `call.h` and `call2.h`, define `_Array`.

## arraylen {#arraylen}

| Prototype | Registers | Result |
|---|---|---|
| `int64_t arraylen(const void* array, size_t item_size)` | `rdi`, `rsi` | Items before the first one full of zeros, `KO` when `array` is `NULL` or `item_size` is 0 |

```c "C"
int values[] = {1, 2, 3, 0};
int64_t count = arraylen(values, sizeof(int)); // 3
```

> [!WARNING]
> The array must end with an item full of zeros: nothing else stops the count.

## Call an array of functions {#call}

| Function | Registers | Calls |
|---|---|---|
| `call_array(array)` | `rdi` | Until the `NULL` item, first to last |
| `call_rarray(array)` | `rdi` | Same, last to first |
| `call_array_(start, end)` | `rdi`, `rsi` | The range, `end` excluded, first to last |
| `call_rarray_(start, end)` | `rdi`, `rsi` | Same, last to first |

They return `OK`, or `KO` when a pointer is `NULL`.

```c "C"
static void hello(void) { /* ... */ }
static void world(void) { /* ... */ }

void (*const functions[])(void) = {hello, world, NULL};
call_array(functions);                     // hello, world
call_rarray_(functions, functions + 2);    // world, hello
```

## With arguments {#arguments}

`call_array2_` and `call_rarray2_` take a third argument, `rdx` = n: each function receives the n values pushed on the stack before the call, first in `rdi` to `r9`, then on the stack.

> [!IMPORTANT]
> NASM only: C can't push the values. `_start` uses them to give `argc`, `argv`, `envp` and `auxv` to the constructors.
