+++
title = "Work on the library"
summary = "Build, test and check libasmatic, add a function."
section = "guide"
order = 40
keywords = "development build make tests gtest ctest xstyle pre-commit hook contribute add function"
+++

## Commands {#commands}

| Command | Effect |
|---|---|
| `make` | Configure and build into `build/` |
| `make debug` / `asan` / `optimized` | Build in this mode |
| `make tests` | Build in Debug and run the unit tests |
| `make release` | Debug, Asan and Optimized builds |
| `make package` | RPM / DEB / Arch packages of every variant |
| `make fclean` | Remove `build/` |

## Folders {#folders}

| Path | Content |
|---|---|
| `src/asmatic/<group>/*.asm` | One function family per file |
| `include/asmatic-asm/**/*.inc` | NASM include files |
| `include/asmatic/**/*.h` | C / C++ headers, one per source file |
| `tests/<group>/*.cpp` | GoogleTest tests, same tree as the sources |
| `docs/site/` | Sources of this site, built by `docs/site/build.sh` |
| `bin/` | Static `nasm` and `ld` |

## Tests {#tests}

| Tested | How |
|---|---|
| `strlen`, `arraylen` | Reference loop, alignments, page guard, errors |
| `call_*array*` | Order, sizes, 0 to 12 arguments, ABI |
| `_start` | Programs without libc: arrays, arguments, exits, `thread_local`, canary |
| `.inc` files | Values compared with the libc and kernel headers |

## Add a function {#add}

1. Write `src/asmatic/<group>/<name>.asm`, with `default rel` and the `.note.GNU-stack` section.
2. Add it to `SRC` in `CMakeLists.txt`; `cmake --build build --target get_unregistered_files` lists the forgotten ones.
3. Write its header, then its test in `tests/<group>/`.

> [!IMPORTANT]
> Take the address of a label with `lea reg, [label]`, never `mov reg, label`: the second one can't be used in a PIE.

## Style check {#style}

```bash "Terminal"
git config core.hooksPath .githooks   # once per clone
```

The hook runs [xstyle](https://github.com/TsukiNi22/xstyle) on the staged lines and refuses a `major` issue.
