+++
title = "Tableaux"
summary = "arraylen compte les éléments d'un tableau, call_array et ses variantes appellent un tableau de fonctions."
keywords = "tableau array arraylen call_array call_rarray call_array_ call_rarray_ call_array2_ call_rarray2_ pointeurs de fonctions"
+++

En-têtes `asmatic/array/len.h`, `call.h` et `call2.h`, define `_Array`.

## arraylen {#arraylen}

| Prototype | Registres | Résultat |
|---|---|---|
| `int64_t arraylen(const void* array, size_t item_size)` | `rdi`, `rsi` | Éléments avant le premier rempli de zéros, `KO` si `array` est `NULL` ou `item_size` vaut 0 |

```c "C"
int values[] = {1, 2, 3, 0};
int64_t count = arraylen(values, sizeof(int)); // 3
```

> [!WARNING]
> Le tableau doit finir par un élément rempli de zéros : rien d'autre n'arrête le compte.

## Appeler un tableau de fonctions {#call}

| Fonction | Registres | Appelle |
|---|---|---|
| `call_array(array)` | `rdi` | Jusqu'à l'élément `NULL`, de la première à la dernière |
| `call_rarray(array)` | `rdi` | Pareil, de la dernière à la première |
| `call_array_(start, end)` | `rdi`, `rsi` | L'intervalle, `end` exclu, de la première à la dernière |
| `call_rarray_(start, end)` | `rdi`, `rsi` | Pareil, de la dernière à la première |

Elles renvoient `OK`, ou `KO` si un pointeur est `NULL`.

```c "C"
static void hello(void) { /* ... */ }
static void world(void) { /* ... */ }

void (*const functions[])(void) = {hello, world, NULL};
call_array(functions);                     // hello, world
call_rarray_(functions, functions + 2);    // world, hello
```

## Avec des arguments {#arguments}

`call_array2_` et `call_rarray2_` prennent un troisième argument, `rdx` = n : chaque fonction reçoit les n valeurs empilées avant l'appel, d'abord dans `rdi` à `r9`, puis sur la pile.

> [!IMPORTANT]
> NASM seulement : le C ne peut pas empiler les valeurs. `_start` les utilise pour donner `argc`, `argv`, `envp` et `auxv` aux constructeurs.
