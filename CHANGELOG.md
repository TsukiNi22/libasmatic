# Changelog
All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

| Scope | Content |
| ----- | ------- |
| `In Progress` | Work that hasn't been completed yet (typically listed under [pre-release]) |
| `Added`       | New features, files, or sections introduced in this release |
| `Removed`     | Existing features, files, or sections that have been deleted |
| `Changed`     | Existing features or sections that were modified (behavior, structure, or content) |
| `Fixed`       | Bugs or issues that have been resolved |

> [!NOTE]
> The `(unofficial)` version are sub-versions (typically fixes) that don't have associated tag.
> A package built at this version is not guaranteed!

---

## [pre-release] (empty)

## [v0.3.0-pre] - 2026-12-11
### Changed
- **[MAJOR]** CMake target renamed `asmatic`: `find_package(asmatic)`, `asmatic::asmatic` (packages unchanged)
- **[MAJOR]** Sources in `src/asmatic/`, NASM include files in `include/asmatic-asm/` (`error/` renamed `exception/`)
- `_start`: fini array called last to first, offsets written with the `.inc` constants

### Fixed
- `default rel` in every source: the functions link into a PIE
- `_start`: `argc`, `argv`, `envp` read at the right place, `rbp` = 0 at the entry
- `_start`: stack aligned for every call, also when `exit` is called from a function

### Added
- `utils/limits.inc` (`INTn_MIN`, `INTn_MAX`, `UINTn_MAX`) and `utils/enum.inc` (`enum_new` / `enum`)
- `utils/define.inc`: sizes, sign bits, masks, `NULL`, `TRUE` / `FALSE`, `EOF`, `ASCII_*`
- `system/define.inc` (`PAGE_SIZE`, `STACK_*`, `STD*_FILENO`) and `system/limits.inc` (`PATH_MAX`, `REG_ARGS_MAX`...)
- `call_array` / `call_rarray`: calls an array of function pointers ended by `NULL`, in order / reversed
- `call_array_` / `call_rarray_`: same on a range `[start, end)` (init / fini arrays)
- `call_array2_` / `call_rarray2_`: same with `n` arguments taken from the caller stack
- `_start`: `.preinit_array`, globals `environ`, `auxv`, `_argc`, `_argv`
- `_start`: exit points `exit`, `exit0`, `exit1`, `exit2`

[v0.3.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.2.0-pre...v0.3.0-pre

## [v0.2.0-pre] - 2026-12-09
### Added
- `_start`: entry point without libc (argc, argv, envp, auxv given to `main`, init / fini arrays, `exit_group`)
- `strlen` and `arraylen` (items of any size, ended by an all-zero item), `-1` (`KO`) on error
- Include files `libasmatic/error/define.inc` (`OK`, `KO`) and `libasmatic/system/call.inc` (system call numbers)

### Removed
- C header `libasmatic/asmatic.h` and `asm_strlen` (replaced by `strlen`)

### Changed
- NASM include folders of the library sources, workflow cache keys with the `.inc` files

[v0.2.0-pre]: https://github.com/TsukiNi22/libasmatic/releases/tag/v0.2.0-pre

## [v0.1.0-pre] - 2026-12-08
### Added
- NASM x86-64 static library `libasmatic.a` built with CMake (`ASM_NASM`), C header `libasmatic/asmatic.h`
- `asm_strlen`: length of a C string (`0` for `NULL`)
- GoogleTest unit tests (Debug and AddressSanitizer), RPM / DEB / Arch packages (`-op`, `-db`, `-as`, `-dev`)
- Workflows: lint, unit tests, build, signed packages on `gh-pages`, GitHub release, docs

[v0.1.0-pre]: https://github.com/TsukiNi22/libasmatic/releases/tag/v0.1.0-pre
