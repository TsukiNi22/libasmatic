+++
title = "Installation"
summary = "Install libasmatic from the signed RPM / DEB / Arch packages, from the sources with CMake, or use the Docker image."
section = "guide"
order = 10
keywords = "install setup.sh packages rpm deb arch dnf apt pacman cmake docker pre release pruned"
+++

An x86-64 CPU and a Linux kernel are enough: the static `nasm` and `ld` are in the repository.

## Packages {#packages}

`setup.sh` detects the distribution, adds the signed repository and its GPG key, then installs the package:

```bash "Terminal"
curl -fsSL https://raw.githubusercontent.com/TsukiNi22/libasmatic/main/setup.sh | bash -s -- --install
```

| Argument | Effect |
|---|---|
| `--install` | Also install the package |
| `--pre` | Select the pre-release package (`libasmatic-pre`) |
| `--pruned` | Select the package without `_start` (`libasmatic-pruned`) |
| `--no-sudo` | Run without `sudo` (already root) |

> [!WARNING]
> Fedora (`rpm`), Debian (`deb`) and Arch (`pacman`) based distributions only.

## Which package {#which}

| Package | Content |
|---|---|
| `libasmatic` | The default packages: `libasmatic-dev` + `libasmatic-op` |
| `libasmatic-dev` | Headers, `.inc` files, CMake configuration |
| `libasmatic-op` | Optimized library, `libasmatic.a` |
| `libasmatic-db` | Debug library with DWARF symbols, `libasmatic_debug.a` |
| `libasmatic-as` | Library for programs built with ASan, `libasmatic_asan.a` |
| `libasmatic-dev-op` / `-db` / `-as` | CMake configuration of each variant |

Two suffixes exist: `-pruned` is the library [without `_start`](page:overview#two-libraries), `-pre` is the pre-release version, replaced by a stable one of the same version or higher.

## From the sources {#sources}

Installs the headers and the Debug, Asan and Optimized libraries into `/usr/local`:

```bash "Terminal"
git clone https://github.com/TsukiNi22/libasmatic.git
cd libasmatic
export BUILD_DIR=build
cmake -S . -B $BUILD_DIR
sudo cmake --build $BUILD_DIR --target install_release --parallel $(nproc)
```

| Needed | Version | Fedora | Debian / Ubuntu | Arch |
|---|---|---|---|---|
| CMake | >= 3.20 | `cmake` | `cmake` | `cmake` |
| Clang and GoogleTest (tests only) | C++20 | `clang gtest-devel` | `clang libgtest-dev` | `clang gtest` |
| ccache (optional) | any | `ccache` | `ccache` | `ccache` |

## Docker {#docker}

[`ghcr.io/tsukini22/pruned`](https://github.com/TsukiNi22/docker-image) is built from scratch: `nasm`, `ld`, `tcc`, `libasmatic-pre` and a static `bash`.

```bash "Terminal"
docker run --rm -v "$PWD:/workspace" ghcr.io/tsukini22/pruned bash -c \
    'nasm -f elf64 -I /usr/include/asmatic-asm/ main.asm && ld -u _start -o main main.o /usr/lib64/libasmatic.a'
```

`-u _start` makes `ld` take `_start` from the `.a`.

Next: [your first program](page:first-program).
