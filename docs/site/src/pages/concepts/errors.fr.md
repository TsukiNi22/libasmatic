+++
title = "Erreurs"
summary = "Les deux sortes d'erreurs : un code de retour quand l'appelant peut réagir, la fin du programme quand il ne peut pas."
keywords = "erreurs code de retour OK KO -1 fatal panic terminate code de sortie NULL"
+++

## Deux sortes {#kinds}

| Sorte | Ce qui se passe | Exemple |
|---|---|---|
| Code de retour | La fonction renvoie `KO` (-1), le programme continue | `arraylen(NULL, 4)` |
| Fatale | Message sur stderr, puis fin immédiate du programme | Un canari modifié |

## Codes de retour {#codes}

`OK` vaut 0 et `KO` vaut -1, toujours. En C, `ASMATIC_OK` et `ASMATIC_KO` existent toujours ; les noms courts seulement s'ils sont libres.

> [!WARNING]
> `strlen` renvoie un `size_t` : son `KO` se lit `SIZE_MAX`.

## Erreurs fatales {#fatal}

[`fatal`, `panic` et `terminate`](page:exception) ne lancent ni fonction atexit ni destructeur : l'état du programme n'est plus fiable. Pour quitter normalement avec un code d'erreur, utiliser [`exit`](page:start#exit).
