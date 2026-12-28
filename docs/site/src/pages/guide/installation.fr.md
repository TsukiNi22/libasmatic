+++
title = "Installation"
summary = "Installer libasmatic depuis les paquets signés RPM / DEB / Arch, depuis les sources avec CMake, ou utiliser l'image Docker."
keywords = "installer setup.sh paquets rpm deb arch dnf apt pacman cmake docker pré-version pruned"
+++

Un processeur x86-64 et un noyau Linux suffisent : `nasm` et `ld` statiques sont dans le dépôt.

## Paquets {#packages}

`setup.sh` détecte la distribution, ajoute le dépôt signé et sa clé GPG, puis installe le paquet :

```bash "Terminal"
curl -fsSL https://raw.githubusercontent.com/TsukiNi22/libasmatic/main/setup.sh | bash -s -- --install
```

| Argument | Effet |
|---|---|
| `--install` | Installe aussi le paquet |
| `--pre` | Choisit le paquet de pré-version (`libasmatic-pre`) |
| `--pruned` | Choisit le paquet sans `_start` (`libasmatic-pruned`) |
| `--no-sudo` | Sans `sudo` (déjà root) |

> [!WARNING]
> Seulement les distributions basées sur Fedora (`rpm`), Debian (`deb`) et Arch (`pacman`).

## Quel paquet {#which}

| Paquet | Contenu |
|---|---|
| `libasmatic` | Les paquets par défaut : `libasmatic-dev` + `libasmatic-op` |
| `libasmatic-dev` | En-têtes, fichiers `.inc`, configuration CMake |
| `libasmatic-op` | Bibliothèque optimisée, `libasmatic.a` |
| `libasmatic-db` | Bibliothèque de débogage avec symboles DWARF, `libasmatic_debug.a` |
| `libasmatic-as` | Bibliothèque pour les programmes compilés avec ASan, `libasmatic_asan.a` |
| `libasmatic-dev-op` / `-db` / `-as` | Configuration CMake de chaque variante |

Deux suffixes existent : `-pruned` est la bibliothèque [sans `_start`](page:overview#two-libraries), `-pre` est la pré-version, remplacée par une version stable égale ou supérieure.

## Depuis les sources {#sources}

Installe les en-têtes et les bibliothèques Debug, Asan et Optimized dans `/usr/local` :

```bash "Terminal"
git clone https://github.com/TsukiNi22/libasmatic.git
cd libasmatic
export BUILD_DIR=build
cmake -S . -B $BUILD_DIR
sudo cmake --build $BUILD_DIR --target install_release --parallel $(nproc)
```

| Nécessaire | Version | Fedora | Debian / Ubuntu | Arch |
|---|---|---|---|---|
| CMake | >= 3.20 | `cmake` | `cmake` | `cmake` |
| Clang et GoogleTest (tests seulement) | C++20 | `clang gtest-devel` | `clang libgtest-dev` | `clang gtest` |
| ccache (optionnel) | toutes | `ccache` | `ccache` | `ccache` |

## Docker {#docker}

[`ghcr.io/tsukini22/pruned`](https://github.com/TsukiNi22/docker-image) est construite à partir de rien : `nasm`, `ld`, `tcc`, `libasmatic-pre` et un `bash` statique.

```bash "Terminal"
docker run --rm -v "$PWD:/workspace" ghcr.io/tsukini22/pruned bash -c \
    'nasm -f elf64 -I /usr/include/asmatic-asm/ main.asm && ld -u _start -o main main.o /usr/lib64/libasmatic.a'
```

`-u _start` fait prendre `_start` à `ld` dans le `.a`.

Ensuite : [votre premier programme](page:first-program).
