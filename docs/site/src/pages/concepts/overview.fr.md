+++
title = "Vue d'ensemble"
summary = "De quoi libasmatic est faite, les deux bibliothèques, la convention d'appel de chaque fonction."
keywords = "architecture groupes convention d'appel abi system v registres pruned pie default rel alignement pile"
+++

libasmatic remplace la libc dans un programme statique : le démarrage du programme et les fonctions, écrits en NASM.

## Groupes {#groups}

| Groupe | Fonctions |
|---|---|
| [`start`](page:start) | `_start`, `exit`, `atexit`, `stack_smashed`... |
| [`string`](page:string) | `strlen` |
| [`array`](page:array) | `arraylen`, `call_array`... |
| [`exception`](page:exception) | `fatal`, `panic`, `terminate` |

## Deux bibliothèques {#two-libraries}

| Bibliothèque | Cible CMake | À utiliser quand |
|---|---|---|
| `libasmatic.a` | `asmatic::asmatic` | Le programme n'a pas de libc : libasmatic le démarre |
| `libasmatic-pruned.a` | `asmatic::pruned` | La libc démarre le programme, seules les fonctions sont voulues |

La version pruned n'a ni `_start`, ni `exit*`, ni `atexit`, ni `stack_smashed`, ni globale. **Lier l'une des deux, jamais les deux.**

## Convention d'appel {#convention}

Chaque fonction suit l'ABI System V (Linux x86-64) : le C peut donc l'appeler directement.

| Quoi | Où |
|---|---|
| Arguments | `rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9`, puis la pile |
| Résultat | `rax` |
| Préservés | `rbx`, `rbp`, `r12` à `r15` |
| Pile | `rsp` est un multiple de 16 avant chaque `call` |

[`salign` et `salignz`](page:includes#utils-macro) alignent la pile en NASM.

## Indépendant de la position {#position}

Chaque adresse est calculée depuis l'instruction courante (`default rel`) : la bibliothèque se lie dans un exécutable normal et dans un PIE. Sa limite sans chargeur dynamique est dans la [FAQ](page:faq#pie).
