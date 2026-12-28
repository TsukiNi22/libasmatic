+++
title = "Démarrage et sortie"
summary = "exit, exit0 à exit3, _exit, atexit, stack_smashed et les globales écrites par _start."
keywords = "démarrage sortie exit exit0 exit1 exit2 exit3 _exit atexit __stack_chk_fail stack_smashed _argc _argv _environ _auxv"
+++

En-tête `asmatic/start.h`, define `_Start`. Absent de la [bibliothèque pruned](page:overview#two-libraries).

## Sortie {#exit}

| Fonction | Registres | Effet |
|---|---|---|
| `void exit(int code)` | `rdi` | Fonctions atexit, destructeurs, puis la fin |
| `void _exit(int code)` | `rdi` | La fin immédiate |
| `void exit0(void)` | - | Saute avant les constructeurs |
| `void exit1(void)` | - | Saute avant `main` |
| `void exit2(void)` | - | Saute après les fonctions atexit |
| `void exit3(void)` | - | Saute après les destructeurs |

Aucune ne revient. Seul l'octet bas du code de sortie est gardé : `exit(256)` donne 0. Les étapes sautées sont dans [Vie d'un programme](page:program-flow#jump).

## atexit {#atexit}

```c "C"
int atexit(void (*function)(void));
```

Enregistre une fonction lancée après `main` ou `exit`, dernière enregistrée d'abord, 32 au plus. Renvoie `OK`, ou `KO` si `function` est `NULL` ou si la table est pleine. Fait un [panic](page:exception) une fois que ces fonctions ont commencé.

## Canari de pile {#canary}

| Fonction | Appelée par |
|---|---|
| `__stack_chk_fail` | Le code ajouté par gcc et clang avec `-fstack-protector*` |
| `stack_smashed` | `_canary_fini`, ou vous : même fonction, nom plus clair |

Les deux terminent le programme avec `FATAL_STACK_SMASH`, code de sortie 4. Voir [le canari](page:tls#canary).

## Globales {#globals}

| Nom | Type C | Contenu |
|---|---|---|
| `_argc` | `long` | Nombre d'arguments |
| `_argv` | `char**` | Arguments, terminés par `NULL` |
| `_environ` | `char**` | Environnement, terminé par `NULL` |
| `_auxv` | `unsigned long*` | Vecteur auxiliaire : paires (type, valeur), voir [`AUXV_*`](page:includes#system-args) |

Elles sont écrites avant les constructeurs : toute fonction peut les lire.
