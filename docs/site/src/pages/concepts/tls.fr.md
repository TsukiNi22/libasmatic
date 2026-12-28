+++
title = "thread_local et canari de pile"
summary = "Comment _start règle fs, où sont les variables thread_local, comment le canari détecte un débordement de tampon."
keywords = "tls stockage local thread thread_local fs tcb tdata tbss arch_prctl PT_TLS canari protection pile débordement AT_RANDOM FATAL_TLS"
+++

Le compilateur lit les variables `thread_local` et le canari de pile par le registre `fs`. Le noyau démarre un programme avec `fs` à 0 : `_start` lui donne un bloc avant toute autre fonction.

## Le bloc {#block}

```text "tls_block (4096)"
low address                                          high address
|  free  |  .tdata (copied)  |  .tbss (zeros)  |  TCB (64 bytes) |
                                               ^
                                               fs
```

| Adresse | Contenu |
|---|---|
| sous `fs` | Les variables `thread_local` : `.tdata` a des valeurs initiales, `.tbss` est à 0 |
| `fs:0` | Adresse du bloc lui-même, demandée par l'ABI |
| `fs:0x28` | Le canari |

`_start` trouve la taille et les valeurs initiales dans l'en-tête de programme `PT_TLS`, puis règle `fs` avec l'appel système `arch_prctl(ARCH_SET_FS)`.

## Limites {#limits}

| Limite | Valeur |
|---|---|
| Toutes les variables `thread_local` ensemble | 4032 octets (`TLS_SIZE - TCB_SIZE`) |
| Alignement d'une variable | 64 (`TLS_ALIGN`) |

Au-delà, le programme se termine avant `main` avec `FATAL_TLS`, code de sortie 5.

> [!NOTE]
> Ce bloc est celui du thread principal. libasmatic ne crée pas de threads.

## Canari {#canary}

Un canari est un nombre secret mis sur la pile à l'entrée d'une fonction et vérifié avant son `ret`. Un débordement qui atteint l'adresse de retour le change d'abord : `stack_smashed` termine le programme avec le code de sortie 4.

- Il est différent à chaque démarrage : 8 des octets aléatoires donnés par le noyau (`AT_RANDOM`).
- Sans eux, il vient du compteur du processeur et de l'adresse de la pile.
- Son octet le plus bas vaut 0, ce qui arrête une copie ou une lecture de chaîne.

En C, `-fstack-protector`, `-strong` ou `-all` l'ajoute. En NASM :

```nasm "NASM"
%include "system/canary.inc"
extern stack_smashed

copy:
    _canary_init ; avant toute autre chose sur la pile
    ; la fonction
    _canary_fini ; rsp restauré avant, change r11
    ret
```
