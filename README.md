# libasmatic

<p align="center">
  <img alt="Version" src="https://img.shields.io/github/v/release/TsukiNi22/libasmatic">
  <img alt="CI" src="https://github.com/TsukiNi22/libasmatic/actions/workflows/dispatch.yml/badge.svg">
  <img alt="Last commit" src="https://img.shields.io/github/last-commit/TsukiNi22/libasmatic">
  <img alt="License" src="https://img.shields.io/github/license/TsukiNi22/libasmatic">
</p>

> [!TIP]
> Documentation [TsukiNi22/libasmatic](https://tsukini22.github.io/libasmatic/docs/) (v0.2.0-pre).

NASM x86-64 static library (`libasmatic.a`) with its own `_start` and `.inc` files.

> I hope you like low-level programming. Take a deep breath if you can ._.

### Table of Contents
 - [Dependencies](#dependencies)
 - [Packages](#packages)
 - [Quick Setup - 1 (all)](#quick-setup---1-all)
 - [Quick Setup - 2 (Limited)](#quick-setup---2-limited)
 - [Usage](#usage)
 - [Unit tests](#unit-tests)
 - [Pre-commit hook](#pre-commit-hook)
 - [Workflows/Release](#workflowsrelease)
 - [License](#license)

## Dependencies

> [!CAUTION]
> This project's license does not apply to the content of the dependencies used by `libasmatic`.

Build requirements (only needed for the [Quick Setup 1](#quick-setup---1-all)):

| Name | Version | Fedora (`dnf`) | Debian/Ubuntu (`apt`) | Arch (`pacman`) |
| ---- | ------- | -------------- | --------------------- | --------------- |
| `nasm` / `cmake` | `>= 2.15` / `>= 3.20` | `nasm cmake` | `nasm cmake` | `nasm cmake` |
| `clang++` + GoogleTest (tests only) | C++20 | `clang gtest-devel` | `clang libgtest-dev` | `clang gtest` |
| `ccache` **[OPTIONAL]** | any | `ccache` | `ccache` | `ccache` |

> [!WARNING]
> x86-64 Linux only (System V ABI, ELF64).

## Packages

> [!NOTE]
> `<package_name>-pre` is the pre-release/unstable version, made obsolete by a stable one of the same version or higher.

| File Name | Content |
| --------- | ------- |
| `libasmatic` | Default packages (`libasmatic-dev`, `libasmatic-op`) |
| `libasmatic-dev` | Header and global CMake configuration |
| `libasmatic-dev-op` / `-db` / `-as` | CMake configuration of each variant |
| `libasmatic-op` | Optimized library (`libasmatic.a`) |
| `libasmatic-db` | Debug library with DWARF symbols (`libasmatic_debug.a`) |
| `libasmatic-as` | Debug library for programs built with ASan (`libasmatic_asan.a`) |

## Quick Setup - 1 (all)
> Setup into `/usr/local`

### Clone the repository
```bash
git clone https://github.com/TsukiNi22/libasmatic.git
cd libasmatic
```

### Install the lib
```bash
export BUILD_DIR=build
cmake -S . -B $BUILD_DIR
sudo cmake --build $BUILD_DIR --target install_release --parallel $(nproc) # Debug, Asan & Optimized variants
```

### Include
```cmake
find_package(libasmatic 0.2.0 CONFIG REQUIRED)
target_link_libraries(<target> PRIVATE libasmatic::libasmatic)
```

```nasm
%include "libasmatic/error/define.inc"   ; found through -I <prefix>/include
extern strlen
```

| Include | Content |
| ------- | ------- |
| `libasmatic/error/define.inc` | `OK` (0), `KO` (-1) |
| `libasmatic/system/call.inc` | `SYS_*` system call numbers |

| Symbol | Registers | Result |
| ------ | --------- | ------ |
| `strlen` | `rdi` = string | length, `-1` for `NULL` |
| `arraylen` | `rdi` = array, `rsi` = item size | items before the all-zero item, `-1` on error |
| `_start` | - | calls `main(argc, argv, envp, auxv)` then `exit_group` |

## Quick Setup - 2 (Limited)
> Setup into `/usr`

> [!WARNING]
> Restriction: `fedora-based (rpm)`, `debian-based (deb)`, `arch-based (pacman)`

No clone needed. The script:
1. detects the distribution;
2. adds the signed package repository (`gh-pages`) and its GPG key;
3. installs `libasmatic` with `--install`.

```bash
curl -fsSL https://raw.githubusercontent.com/TsukiNi22/libasmatic/main/setup.sh | bash -s
```

or with `wget`:

```bash
wget -qO- https://raw.githubusercontent.com/TsukiNi22/libasmatic/main/setup.sh | bash -s
```

| Argument | Effect |
| -------- | ------ |
| `--install` | Also install the package |
| `--pre` | Select the pre-release package (`libasmatic-pre`) |
| `--no-sudo` | Run without `sudo` (already root) |

## Usage

```bash
make                                                      # Configure & build into build/
make debug / asan / optimized                             # Build in this mode
make tests                                                # Build (Debug) and run the unit tests
make release                                              # Debug, Asan & Optimized builds
make package                                              # RPM / DEB / Arch packages of every variant
cmake --build build --target get_unregistered_files       # .asm files missing from SRC
```

| Path | Content |
| ---- | ------- |
| `src/<group>/*.asm` | One function per file, listed in `SRC` |
| `include/libasmatic/**/*.inc` | NASM include files, installed like headers |
| `tests/<group>/*.cpp` | GoogleTest unit tests, mirroring `src/` |

> [!IMPORTANT]
> Each `.asm` file keeps `default rel` and the `.note.GNU-stack` section (PIC, no executable stack).

## Unit tests

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTS=ON
cmake --build build --parallel $(nproc)                   # ./unit_tests at the root
(cd build && ctest --output-on-failure)
```

## Pre-commit hook

`.githooks/pre-commit` runs [xstyle](https://github.com/TsukiNi22/xstyle) on the staged lines and refuses a `major` issue.

```bash
git config core.hooksPath .githooks                       # once per clone
git commit --no-verify                                    # skip the hook once
```

## Workflows/Release
### Workflows
`Dispatch (CI/CD)` runs on every push and triggers lint, unit tests, build, packages, release and docs: see [readme/workflows.md](readme/workflows.md).

### Pre-Release (unstable)
A tag `vX.Y.Z-<suffix>` or a commit containing `[build]` publishes the `-pre` packages.

### Release (stable)
A tag `vX.Y.Z` (= `project(... VERSION X.Y.Z)`, section in `CHANGELOG.md`) publishes the stable packages and the GitHub release.

## License
[MIT](LICENSE)
