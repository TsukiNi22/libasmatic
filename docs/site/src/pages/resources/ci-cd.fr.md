+++
title = "CI / CD"
summary = "Ce qui tourne sur GitHub quand un commit ou un tag est poussé, et comment une version est publiée."
keywords = "ci cd github actions workflow release pré-version tag paquets lint tests unitaires pages"
+++

## Workflows {#workflows}

| Workflow | Rôle |
|---|---|
| `Dispatch (CI/CD)` | Chaque push de `main` ou tag `v*` : décide de ce qui tourne |
| `Lint (CI)` | `shellcheck`, `actionlint` et `xstyle` |
| `Unit Tests (CI)` | GoogleTest en Debug, puis avec AddressSanitizer |
| `Build (CI)` | Builds Debug, Asan et Optimized |
| `Build - Packages (CI/CD)` | Paquets RPM / DEB / Arch, signés et publiés |
| `Release - GitHub (CD)` | Release GitHub d'un tag, notes tirées de l'[historique](page:changelog) |
| `Docs - Pages (CD)` | Publie ce site |

Un commit qui contient `[ignore]` saute tout.

## Publier une version {#publish}

| Poussé | Publié |
|---|---|
| Tag `vX.Y.Z-<suffixe>`, ou un commit avec `[build]` | Les paquets `-pre` |
| Tag `vX.Y.Z` | Les paquets stables et la release GitHub |

La version du tag est celle de `project(... VERSION X.Y.Z)` dans `CMakeLists.txt`, avec sa section dans `CHANGELOG.md`.
