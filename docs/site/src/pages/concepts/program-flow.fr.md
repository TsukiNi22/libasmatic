+++
title = "Vie d'un programme"
summary = "Ce que fait _start du noyau jusqu'à exit_group, et où saute chaque fonction de sortie."
keywords = "_start main exit atexit preinit init fini constructeur destructeur exit_group étapes ordre"
+++

## Les étapes {#steps}

| Étape | Ce qui tourne | Ordre |
|---|---|---|
| 1. Préparation | Globales (`_argc`, `_argv`, `_environ`, `_auxv`), adresses d'un [PIE statique](page:faq#pie), puis `fs` ([TLS et canari](page:tls)) | - |
| 2. preinit | `.preinit_array` (déjà fait par `ld.so` dans un programme `-pie`) | de la première à la dernière |
| 3. init | `.init_array` : les constructeurs C / C++ | de la première à la dernière |
| 4. main | `main(argc, argv, envp, auxv)` | - |
| 5. atexit | Fonctions données à [`atexit`](page:start#atexit) | dernière enregistrée d'abord |
| 6. fini | `.fini_array` : les destructeurs | de la dernière à la première |
| 7. Fin | `exit_group` avec le code de sortie | - |

Les fonctions preinit et init reçoivent aussi `argc`, `argv`, `envp` et `auxv`.

## Sauter à une étape {#jump}

Chaque fonction de sortie entre dans cette liste à une étape, depuis n'importe quelle fonction, tant que [cette étape n'a pas commencé](#guard). Les étapes suivantes tournent ensuite normalement.

| Fonction | Étape suivante | Sauté |
|---|---|---|
| `exit0()` | 3. init | le reste de preinit |
| `exit1()` | 4. main | le reste de preinit et init |
| `exit(code)` | 5. atexit | le reste de main |
| `exit2()` | 6. fini | atexit |
| `exit3()` | 7. fin | atexit et fini |
| `_exit(code)` | 7. fin | atexit et fini |

## Une étape ne tourne jamais deux fois {#guard}

`exit`, `exit0`, `exit1`, `exit2` et `atexit` font un [panic](page:exception) si leur étape a déjà commencé. Par exemple, `exit` appelée par une fonction atexit :

```text "stderr, code de sortie 3"
[FATAL] exit called during or after prefini
Program terminated without proper cleanup (don't look at me, I just print the message ._.)
```

« prefini » est le nom de l'étape atexit dans les messages. Pour quitter depuis une fonction atexit ou un destructeur, utiliser `exit3` ou `_exit`.
