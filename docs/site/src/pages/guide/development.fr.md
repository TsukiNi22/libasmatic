+++
title = "Développer la bibliothèque"
summary = "Compiler, tester et vérifier libasmatic, ajouter une fonction."
keywords = "développement compiler make tests gtest ctest xstyle pre-commit hook contribuer ajouter fonction"
+++

## Commandes {#commands}

| Commande | Effet |
|---|---|
| `make` | Configure et compile dans `build/` |
| `make debug` / `asan` / `optimized` | Compile dans ce mode |
| `make tests` | Compile en Debug et lance les tests unitaires |
| `make release` | Builds Debug, Asan et Optimized |
| `make package` | Paquets RPM / DEB / Arch de chaque variante |
| `make fclean` | Supprime `build/` |

## Dossiers {#folders}

| Chemin | Contenu |
|---|---|
| `src/asmatic/<group>/*.asm` | Une famille de fonctions par fichier |
| `include/asmatic-asm/**/*.inc` | Fichiers d'inclusion NASM |
| `include/asmatic/**/*.h` | En-têtes C / C++, un par fichier source |
| `tests/<group>/*.cpp` | Tests GoogleTest, même arborescence que les sources |
| `docs/site/` | Sources de ce site, construit par `docs/site/build.sh` |
| `bin/` | `nasm` et `ld` statiques |

## Tests {#tests}

| Testé | Comment |
|---|---|
| `strlen`, `arraylen` | Boucle de référence, alignements, page protégée, erreurs |
| `call_*array*` | Ordre, tailles, 0 à 12 arguments, ABI |
| `_start` | Programmes sans libc : tableaux, arguments, sorties, `thread_local`, canari |
| Fichiers `.inc` | Valeurs comparées aux en-têtes de la libc et du noyau |

## Ajouter une fonction {#add}

1. Écrire `src/asmatic/<group>/<name>.asm`, avec `default rel` et la section `.note.GNU-stack`.
2. L'ajouter à `SRC` dans `CMakeLists.txt` ; `cmake --build build --target get_unregistered_files` liste les oublis.
3. Écrire son en-tête, puis son test dans `tests/<group>/`.

> [!IMPORTANT]
> Prendre l'adresse d'un label avec `lea reg, [label]`, jamais `mov reg, label` : le second est inutilisable dans un PIE.

## Vérification du style {#style}

```bash "Terminal"
git config core.hooksPath .githooks   # une fois par clone
```

Le hook lance [xstyle](https://github.com/TsukiNi22/xstyle) sur les lignes indexées et refuse un problème `major`.
