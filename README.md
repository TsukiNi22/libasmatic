# libasmatic

<p align="center">
  <img alt="Version" src="https://img.shields.io/github/v/release/TsukiNi22/libasmatic">
  <img alt="CI" src="https://github.com/TsukiNi22/libasmatic/actions/workflows/dispatch.yml/badge.svg">
  <img alt="Last commit" src="https://img.shields.io/github/last-commit/TsukiNi22/libasmatic">
  <img alt="License" src="https://img.shields.io/github/license/TsukiNi22/libasmatic">
</p>

> [!TIP]
> Documentation [TsukiNi22/libasmatic](https://tsukini22.github.io/libasmatic/docs/) (v0.11.0-pre).

NASM x86-64 static library (`libasmatic.a`) with its own `_start`, or without it (`libasmatic-pruned.a`).
Standalone by design: no libc, no external library, not even a system `.so`.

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
| `cmake` | `>= 3.20` | `cmake` | `cmake` | `cmake` |
| `clang++` + GoogleTest (tests only) | C++20 | `clang gtest-devel` | `clang libgtest-dev` | `clang gtest` |
| `ccache` **[OPTIONAL]** | any | `ccache` | `ccache` | `ccache` |

> [!NOTE]
> An x86-64 CPU and a Linux kernel are enough: static `nasm` `3.02` and `ld` `2.46.1` in [`bin/`](bin/README.md) (frozen 2026-12-12).

> [!WARNING]
> x86-64 Linux only (System V ABI, ELF64).

## Packages

> [!NOTE]
> `<package_name>-pre` is the pre-release/unstable version, made obsolete by a stable one of the same version or higher.
> `<package_name>-pruned` is the library without `_start` (`libasmatic[_<mode>]-pruned.a`), installable alongside the other one.

| File Name | Content |
| --------- | ------- |
| `libasmatic` | Default packages (`libasmatic-dev`, `libasmatic-op`) |
| `libasmatic-dev` | Header and global CMake configuration |
| `libasmatic-dev-op` / `-db` / `-as` | CMake configuration of each variant |
| `libasmatic-op` | Optimized library (`libasmatic.a`) |
| `libasmatic-db` | Debug library with DWARF symbols (`libasmatic_debug.a`) |
| `libasmatic-as` | Debug library for programs built with ASan (`libasmatic_asan.a`) |
| `libasmatic-pruned` | Default packages without `_start` (`libasmatic-dev`, `libasmatic-op-pruned`) |
| `libasmatic-op-pruned` / `-db-pruned` / `-as-pruned` | Same libraries without `_start` (`libasmatic-pruned.a`...) |
| `libasmatic-dev-op-pruned` / `-db-pruned` / `-as-pruned` | CMake configuration of each variant without `_start` |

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
find_package(asmatic 0.11.0 CONFIG REQUIRED)
target_link_libraries(<target> PRIVATE asmatic::asmatic)   # or asmatic::pruned: without _start (one of them, same symbols)
```

```nasm
%include "asmatic-asm/utils/define.inc"   ; -I <prefix>/include -I <prefix>/include/asmatic-asm (set by CMake)
extern strlen
```

```c
#define _String                                   // optional: one section only (nothing defined = everything)
#include <asmatic.h>                              // C and C++, functions with C linkage
```

| Include | Content |
| ------- | ------- |
| `asmatic.h` | Sections `_Start`, `_String`, `_Array`, `_Exception` (all by default) |
| `asmatic-asm/exception/define.inc` | `OK` (0), `KO` (-1) |
| `asmatic-asm/exception/fatal.inc` | `FATAL_*` exit codes of `fatal` / `panic` |
| `asmatic-asm/system/args.inc` | `ARGS_*`, `AUXV_*`, `AUXV_AT_*`, `MAX_ARG_*`: `argc` to `auxv` |
| `asmatic-asm/system/call.inc` | `SYS_*` system call numbers |
| `asmatic-asm/system/canary.inc` | `CANARY_OFFSET`, `_canary_init` / `_canary_fini` macros |
| `asmatic-asm/system/define.inc` | `NATIVE_SIZE`, `PAGE_SIZE`, `STACK_ALIGN`, `STACK_SLOT_SIZE`, `STDIN_FILENO`-`STDERR_FILENO` |
| `asmatic-asm/system/elf.inc` | `EHDR_*`, `PHDR_*`, `DYN_*`, `RELA_*`: layout of an ELF file |
| `asmatic-asm/system/limits.inc` | `PATH_MAX`, `NAME_MAX`, `PIPE_BUF`, `IOV_MAX`, `REG_ARGS_MAX` |
| `asmatic-asm/system/tls.inc` | `ARCH_*`, `TLS_*`, `TCB_*`: layout of `fs` (includes `elf.inc`) |
| `asmatic-asm/utils/define.inc` | `*_SIZE`, masks, `NULL`, `TRUE` / `FALSE` |
| `asmatic-asm/utils/ascii.inc` | `EOF`, `ASCII_*` control characters |
| `asmatic-asm/utils/constant.inc` | `GOLDEN_RATIO64` |
| `asmatic-asm/utils/limits.inc` | `INTn_MIN`, `INTn_MAX`, `UINTn_MAX` (8, 16, 32, 64 bits) |
| `asmatic-asm/utils/enum.inc` | `enum_new` / `enum`: auto-incremented constants |
| `asmatic-asm/utils/macro.inc` | `salign` / `usalign` (8 bytes), `salignz` (16-aligned `rsp`) |

| Symbol | Registers | Result |
| ------ | --------- | ------ |
| `strlen` | `rdi` = string | length, `-1` (`SIZE_MAX`) for `NULL` |
| `arraylen` | `rdi` = array, `rsi` = item size | items before the all-zero item, `-1` on error |
| `call_array`, `call_rarray` | `rdi` = array ended by `NULL` | calls each pointer, in order / reversed |
| `call_array_`, `call_rarray_` | `rdi` = start, `rsi` = end | same on the range `[start, end)` (init / fini arrays) |
| `call_array2_`, `call_rarray2_` | + `rdx` = n | same, with `n` stack arguments per call |
| `_start` | - | `fs` (TLS, stack canary), preinit / init arrays, `main(argc, argv, envp, auxv)`, atexit functions, fini array (both reversed), `exit_group` |
| `exit` | `rdi` = code (low byte kept) | atexit functions, fini array, then `exit_group(code)` |
| `exit0`, `exit1`, `exit2`, `exit3` | - | from any function: before init / main, after the atexit functions, after fini |
| `_exit` | `rdi` = code (low byte kept) | `exit_group(code)` at once (atexit and fini skipped) |
| `atexit` | `rdi` = function | registers it (32 at most), run last first before fini: `0`, `-1` when `NULL` or full |
| `fatal` | `rdi` = message, `rsi` = `FATAL_*` code | message on stderr (default one when `NULL`), then `exit_group(code)`: no atexit, no fini |
| `panic` | `rdi` = message | `fatal(message, FATAL_PANIC)` |
| `terminate` | `rdi` = code (low byte kept) | `exit_group(code)` at once, no message |
| `stack_smashed`, `__stack_chk_fail` | - | canary changed: `fatal(NULL, FATAL_STACK_SMASH)`, exit code 4 |
| `_argc`, `_argv`, `_environ`, `_auxv` | - | globals set by `_start` before the init arrays |

> [!IMPORTANT]
> `_start` replaces the one of the libc: link with `-nostartfiles` (gcc keeps `crt1.o`'s otherwise, silently).
> `-static -fno-pie`, `-static-pie` and `-pie` all work (up to v0.10.0-pre, constructors crash in a `-static-pie`).

> [!NOTE]
> `exit`, `exit0`, `exit1`, `exit2` and `atexit` panic (exit code 3) when their step has already started.

> [!NOTE]
> `_start` sets `fs`: `thread_local` and `-fstack-protector*` work without libc.
> At most 4032 bytes of `thread_local`, aligned on 64 or less: otherwise `fatal` with `FATAL_TLS` (exit code 5).

> [!NOTE]
> `asmatic::pruned` has no `_start`, `exit*` or globals: it links with the `_start` of the libc.

### Without CMake
> Only `bin/`: no package needed

```bash
mkdir -p build/obj
for f in src/asmatic/*.asm src/asmatic/*/*.asm; do o=${f#src/asmatic/}; bin/nasm -f elf64 -I include/asmatic-asm/ "$f" -o "build/obj/${o//\//_}.o"; done
bin/nasm -f elf64 main.asm && bin/ld -o main main.o build/obj/*.o   # A program linked with the objects of the lib
```

### Docker
> [`ghcr.io/tsukini22/pruned`](https://github.com/TsukiNi22/docker-image): `nasm`, `ld`, `tcc`, `libasmatic-pre` and a static `bash`, from scratch

```bash
docker run --rm -v "$PWD:/workspace" ghcr.io/tsukini22/pruned bash -c \
    'nasm -f elf64 -I /usr/include/asmatic-asm/ main.asm && ld -u _start -o main main.o /usr/lib64/libasmatic.a'   # -u _start: takes _start from the .a
```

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

or from [my-universe](https://tsukini22.github.io/my-universe/), the repositories of every package of mine:

```bash
curl -fsSL https://tsukini22.github.io/my-universe/install.sh | bash -s -- --only libasmatic
sudo dnf install libasmatic                               # or: apt install / pacman -S
```

| Argument | Effect |
| -------- | ------ |
| `--install` | Also install the package |
| `--pre` | Select the pre-release package (`libasmatic-pre`) |
| `--pruned` | Select the package without `_start` (`libasmatic-pruned`) |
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
| `src/asmatic/<group>/*.asm` | One function family per file, in `SRC` |
| `include/asmatic-asm/**/*.inc` | NASM include files, installed like headers |
| `include/asmatic/**/*.h` | C / C++ headers, one per source file |
| `tests/<group>/*.cpp` | GoogleTest unit tests, mirroring `src/asmatic/` |
| `tests/inc/`, `tests/tools/` | `.inc` tests, NASM test helpers |
| `tests/headers/` | `asmatic.h` sections, compile tests (C++ standard headers, C) |
| `bin/` | Static `nasm` and `ld`, their versions and licenses |

> [!IMPORTANT]
> Each `.asm` file keeps `default rel` (rip-relative: usable in a PIE). An address of a label goes through `lea reg, [label]`, never `mov reg, label`.

## Unit tests

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTS=ON
cmake --build build --parallel $(nproc)                   # ./unit_tests at the root
(cd build && ctest --output-on-failure)
```

| Tested | How |
| ------ | --- |
| `strlen`, `arraylen` | Reference loop, alignments, page guard, errors |
| `call_*array*` | Order, sizes, arguments (n = 0-12), ABI |
| `_start` | Program without libc: arrays, arguments, globals, exits, TLS, canary |
| `.inc` files | Constants vs libc / kernel headers, stack macros |
| `asmatic.h` | Sections, standard headers after it, C mode |

> [!NOTE]
> The exception part is not tested yet. With `-DCMAKE_BUILD_TYPE=Asan`, the `strlen` object is linked directly in `unit_tests` (the ASan runtime defines its own `strlen`).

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
