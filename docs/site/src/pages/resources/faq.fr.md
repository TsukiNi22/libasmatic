+++
title = "FAQ"
summary = "Les problèmes courants : _start de la libc utilisé à la place, PIE, codes de sortie 3, 4 et 5."
keywords = "faq problème crt1.o nostartfiles pie segfault code de sortie 3 4 5 windows arm macos threads printf malloc"
+++

## Mon programme utilise encore le _start de la libc {#crt1}

gcc lie `crt1.o` d'abord, sans rien dire. Ajouter `-nostartfiles`, voir [Premier programme](page:first-program#c).

## Le programme peut-il être un PIE ? {#pie}

Oui, avec ou sans chargeur dynamique :

| Lien | Qui corrige les adresses |
|---|---|
| `-static -fno-pie` | Personne : le programme est toujours chargé à la même adresse |
| `-static-pie` | `_start` |
| `-pie` | `ld.so`, qui lance aussi le tableau preinit |

> [!NOTE]
> Jusqu'à la v0.10.0-pre, les constructeurs et destructeurs plantent en PIE statique : utiliser `-static -fno-pie`.

`_start` ne lit pas les relocations compactes : ne pas lier un PIE statique avec `-z pack-relative-relocs`.

## Que veut dire mon code de sortie ? {#exit-code}

Avec une ligne `[FATAL]` sur stderr, voir [les codes](page:exception#codes). Les plus courants :

| Code | Cause |
|---|---|
| 3 | `panic`, ou une fonction de sortie appelée [trop tard](page:program-flow#guard) |
| 4 | [Débordement de tampon](page:tls#canary) sur la pile |
| 5 | Plus de [4032 octets](page:tls#limits) de `thread_local` |

## Où sont printf et malloc ? {#printf}

Elles n'existent pas encore : la bibliothèque contient ce que liste la [référence](page:overview#groups). Utiliser directement les [appels système](page:includes#system-call), ou `asmatic::pruned` à côté d'une libc.

## Windows, macOS, ARM ? {#platforms}

Non : Linux x86-64 seulement (ABI System V, ELF64).
