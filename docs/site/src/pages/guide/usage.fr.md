+++
title = "Utiliser la bibliothèque"
summary = "Lier libasmatic avec CMake, inclure ses fichiers .inc et son en-tête, choisir les sections."
keywords = "cmake find_package target_link_libraries inclure en-tête asmatic.h sections define _String _Array _Start _Exception"
+++

## CMake {#cmake}

```cmake "CMakeLists.txt"
find_package(asmatic 0.11.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE asmatic::asmatic)
target_link_options(my_target PRIVATE -static -nostdlib -nostartfiles)
```

Pour garder le `_start` de la libc, lier plutôt `asmatic::pruned` et enlever la dernière ligne. **Ne jamais lier les deux** : elles contiennent les mêmes symboles.

| Type de build | `asmatic::asmatic` | `asmatic::pruned` |
|---|---|---|
| `Optimized` | `libasmatic.a` | `libasmatic-pruned.a` |
| `Debug` | `libasmatic_debug.a` | `libasmatic_debug-pruned.a` |
| `Asan` | `libasmatic_asan.a` | `libasmatic_asan-pruned.a` |

## Depuis NASM {#nasm}

CMake donne les deux dossiers d'inclusion à NASM. À la main, donner les deux : certains `.inc` en incluent un autre.

```nasm "NASM"
; -I <prefix>/include -I <prefix>/include/asmatic-asm
%include "asmatic-asm/exception/define.inc" ; OK, KO
%include "asmatic-asm/system/call.inc"      ; SYS_*

extern strlen
```

Tous les noms sont dans [Fichiers d'inclusion](page:includes).

## Depuis C et C++ {#c}

```c "C / C++"
#define _String       // optionnel : seulement cette section
#include <asmatic.h>
```

| Define | Fonctions |
|---|---|
| aucun | Tout |
| `_Start` | [Démarrage et sortie](page:start) |
| `_String` | [Chaînes](page:string) |
| `_Array` | [Tableaux](page:array) |
| `_Exception` | [Erreurs fatales](page:exception) |

Les defines sont retirés à la fin de `asmatic.h` : l'inclure de nouveau avec un autre define ajoute une section.

> [!NOTE]
> Les fonctions gardent les noms du standard C, `strlen` par exemple : elles remplacent celles de la libc.
