+++
title = "Erreurs fatales"
summary = "fatal, panic et terminate terminent le programme tout de suite, avec un message et un code de sortie."
keywords = "fatal panic terminate code de sortie FATAL_RAW FATAL_BAD_CODE FATAL_PANIC FATAL_STACK_SMASH FATAL_TLS FATAL_NESTED FATAL_ASSERT FATAL_UNREACHABLE message stderr"
+++

En-tête `asmatic/exception/fatal.h`, define `_Exception`. Aussi dans la bibliothèque pruned.

## Fonctions {#functions}

| Prototype | Registres | Effet |
|---|---|---|
| `void fatal(const char* message, int code)` | `rdi`, `rsi` | Message sur stderr, puis la fin avec `code` |
| `void panic(const char* message)` | `rdi` | `fatal(message, FATAL_PANIC)` |
| `void terminate(int code)` | `rdi` | La fin avec l'octet bas de `code`, sans message |

Aucune ne revient. Aucune fonction atexit ni destructeur ne tourne. Avec un message `NULL`, `fatal` écrit celui par défaut du code.

```c "C"
panic("out of memory"); // code de sortie 3
```

```text "stderr"
[FATAL] out of memory
Program terminated without proper cleanup (what did you even do? O_o)
```

Le texte entre parenthèses est aléatoire, un parmi 16 : ne pas le comparer dans un test.

## Codes {#codes}

Le code est aussi le code de sortie du programme.

| Code | Nom | Cause | Message par défaut |
|---|---|---|---|
| 1 | `FATAL_RAW` | Pas de raison particulière | `no information given` |
| 2 | `FATAL_BAD_CODE` | Code inconnu donné à `fatal` | `invalid fatal code given` |
| 3 | `FATAL_PANIC` | `panic`, par le programme ou la bibliothèque | `panic without a message` |
| 4 | `FATAL_STACK_SMASH` | Un [canari](page:tls#canary) a changé | `stack smashing detected` |
| 5 | `FATAL_TLS` | Trop de [`thread_local`](page:tls#limits) | `thread local storage setup failed` |
| 6 | `FATAL_NESTED` | Pas encore utilisé par la bibliothèque | `exception raised while handling another one` |
| 7 | `FATAL_ASSERT` | Pas encore utilisé par la bibliothèque | `assertion failed` |
| 8 | `FATAL_UNREACHABLE` | Du code qui ne doit jamais tourner a été atteint | `unreachable code reached` |

Tout autre code donné à `fatal` devient `FATAL_BAD_CODE`.
