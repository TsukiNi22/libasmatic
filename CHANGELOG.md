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

## [v0.11.0-pre] - 2026-12-29
### Changed
- `EHDR_*` and `PHDR_*` moved from `system/tls.inc` to `system/elf.inc` (still given by `tls.inc`, which includes it)

### Fixed
- `_start`: the preinit array was run twice in a program started by `ld.so` (`-pie`, also with `ld.so ./prog`)
- `_start`: the addresses stored in the data (init / fini arrays, tables of pointers, `.tdata`) were never corrected in a static PIE, constructors crashed

### Added
- `system/elf.inc`: `EHDR_OFFSET_TYPE`, `EHDR_OFFSET_PHOFF`, `EHDR_OFFSET_PHNUM`, `EHDR_ET_DYN`, `PHDR_PT_INTERP`, `DYN_*` (dynamic section), `RELA_*` (relocations)
- Tests: preinit / init / fini arrays and stored addresses in static, static PIE and PIE programs, the constants of `system/elf.inc`

## [v0.10.0-pre] - 2026-12-28
### Changed
- **[MAJOR]** `ARGS_ARGC` / `ARGS_ARGV` renamed `ARGS_ARGC_OFFSET` / `ARGS_ARGV_OFFSET` (`system/args.inc`)
- `fatal`: the last line on stderr ends with a random text between parentheses (16 of them)

### Added
- `_start` sets `fs` before the preinit array: `thread_local` variables and stack canary (`-fstack-protector*`, `_canary_init` / `_canary_fini`) usable without libc, `FATAL_TLS` (exit code 5) over 4032 bytes or an alignment of 64
- Stack canary: random at each start (`AT_RANDOM`, the cpu counter when it is missing), lowest byte at 0
- `system/tls.inc`: `EHDR_OFFSET_ENTRY`, `PHDR_*` (program headers), `TLS_ALIGN`, `TLS_SIZE`, `TCB_*`
- `utils/constant.inc`: `GOLDEN_RATIO64`
- Tests: `thread_local`, canary and TLS limits in static, static PIE and PIE programs, the new constants, the random end of `fatal`

## [v0.9.0-pre] - 2026-12-27
### Changed
- **[MAJOR]** `atexit`: panic (message on stderr, exit code 3) when the atexit functions have already started, the function was registered but never run before
- Every source has a `.note.GNU-stack` section: no executable stack asked, whatever the default of the linker

### Added
- `stack_smashed` / `__stack_chk_fail`: called when a stack canary changed, `fatal` with `FATAL_STACK_SMASH` (exit code 4), declared in `start.h`, not in `asmatic::pruned`
- `system/canary.inc`: `CANARY_OFFSET` and the `_canary_init` / `_canary_fini` macros (`fs` must be set, `_start` does not do it yet)
- `system/args.inc`: `ARGS_*` (stack at the start), `AUXV_*` and `AUXV_AT_*` (auxiliary vector), `MAX_ARG_STRLEN`, `MAX_ARG_STRINGS`
- `system/tls.inc`: `ARCH_SET_FS`, `ARCH_GET_FS`, `ARCH_SET_GS`, `ARCH_GET_GS`
- `SYS_ARCH_PRCTL` in `system/call.inc`, `NATIVE_SIZE` in `system/define.inc`, `REG_SIZE` in `utils/define.inc`
- Tests: the new constants, the canary macros, `stack_smashed`, `__stack_chk_fail`, the `atexit` panic

## [v0.8.0-pre] - 2026-12-26
### Changed
- **[MAJOR]** `EOF` and the `ASCII_*` characters moved from `utils/define.inc` to `utils/ascii.inc`
- **[MAJOR]** `ASCII_NUL` renamed `ASCII_NULL`
- **[MAJOR]** `exit`, `exit0`, `exit1`, `exit2`: panic (message on stderr, exit code 3) when their step has already started, an endless loop before

### Fixed
- The `.inc` files including another one were not found with `-I <prefix>/include` only: CMake now also gives `<prefix>/include/asmatic-asm` to NASM, the README gives both
- Tests: Asan link (the `_start` of the library clashed with the one of the libc)

### Added
- `fatal(message, code)`, `panic(message)`, `terminate(code)`: end the program without the atexit functions nor the fini array (`exception/fatal.h`, section `_Exception`, also in `asmatic::pruned`)
- `exception/fatal.inc`: exit codes `FATAL_RAW` (1) to `FATAL_UNREACHABLE` (8), each one with a default message
- Tests: `fatal`, `panic`, `terminate`, the step guards of `_start`, the `_Exception` section, the symbols of the pruned library

## [v0.7.0-pre] - 2026-12-18
### Changed
- **[MAJOR]** `exit2`: jumps after the atexit functions, the fini array is now run (the old `exit2`, fini skipped, is `exit3`)
- `_start`: the atexit functions run after `main` / `exit`, before the fini array (last registered first)
- Global symbols typed with their ELF size: functions `:function`, variables `:data N` (`_argc`, `_argv`, `_environ`, `_auxv`, the test tools)

### Fixed
- `call_array2_` / `call_rarray2_`: the argument count compared unsigned on 64 bits (`jbe` on `r14`, a signed 32 bits `jle` on `r14d` before)
- `.bss` of `_start` and of the ABI probes aligned on 8 (NASM gives it 4)

### Added
- `atexit(function)`: registers up to 32 functions run at the exit (`ASMATIC_OK`, `ASMATIC_KO` when `NULL` or full)
- `exit3` (atexit functions and fini skipped) and `_exit(code)` (`exit_group(code)` at once), declared in `start.h`
- `ASMATIC_THREAD_LOCAL` in `define.h` (`thread_local` in C++, `_Thread_local` in C)
- Tests: `exit2`, `exit3`, `_exit`, `atexit` (order, `exit` code, skipped by `exit2`, `NULL` refused, 33rd refused)

## [v0.6.0-pre] - 2026-12-17
### Added
- Library without `_start` (`libasmatic[_debug|_asan]-pruned.a`, target `asmatic::pruned`): no `_start`, `exit*`, `_argc`, `_argv`, `_environ`, `_auxv`, links with the `_start` of the libc
- Packages `libasmatic-pruned`, `libasmatic-op-pruned` / `-db-pruned` / `-as-pruned` and `libasmatic-dev-op-pruned` / `-db-pruned` / `-as-pruned`, installable alongside the ones with `_start`
- `setup.sh --pruned`: selects `libasmatic-pruned` (`libasmatic-pruned-pre` with `--pre`)
- Tests: `Pruned.NoRuntime` (symbols of the pruned library), `Pruned.LinksWithTheLibcStart` (a libc program linked with it)
- CI: `build-packages` checks the `-pruned` packages (RPM, DEB, Arch)
- CI: `notify-docker-image` sends `libasmatic-released` to docker-image after a package publication (`ci`, `global`, `pruned` rebuilt)
- Docs: the `pruned` Docker image (`ghcr.io/tsukini22/pruned`: static `nasm`, `ld`, `tcc`, `bash` and `libasmatic-pre`, from scratch)

## [v0.5.1-pre] - 2026-12-14
### Fixed
- `_start`: the bounds of the preinit / init / fini arrays loaded with a `rip` relative `lea` (an absolute `mov` before), no text relocation when linked with `-pie` / `-static-pie`

## [v0.5.0-pre] - 2026-12-11
### Changed
- **[MAJOR]** Sections of `asmatic.h` renamed `_Start`, `_String`, `_Array` (`_AsmStart`, `_AsmString`, `_AsmArray` before), undefined at the end of the header
- **[MAJOR]** Globals of `_start` renamed `_environ`, `_auxv` (`environ`, `auxv` before)
- `_start`, `call_array2_` / `call_rarray2_`: stack alignment written with the macros of `utils/macro.inc`
- Docs: libasmatic is standalone, no libc, no C++ standard library, no external library

### Fixed
- `exit(code)`: the low byte of `code` is the exit code, the fini array still runs
- `exit2`: exits with the code of `main` / `exit`, `0` before `main`
- `exit0` / `exit1` called from any function: the next steps get `argc`, `argv`, `envp`, `auxv` again

### Added
- `utils/macro.inc`: `salign` / `usalign` (one stack slot), `salignz` (`rsp` down to a multiple of 16)
- Unit tests of the exit points called from each step (preinit, init, main, fini) and of the exit code
- Unit tests of the stack macros, of the sections of `asmatic.h`, compile tests (C++ standard headers after `asmatic.h`, C)

## [v0.4.0-pre] - 2026-12-11
### Changed
- Unit tests of `strlen` renamed `tests/string/len.cpp`, mirror of `src/asmatic/`

### Fixed
- ASan unit tests: the `strlen` of libasmatic is linked, not the ASan interceptor

### Added
- C / C++ header `asmatic.h`: sections `_AsmString`, `_AsmArray`, `_AsmStart` (nothing defined = everything)
- `asmatic/define.h`, one header per source file, `asmatic/version.h` generated by CMake
- Unit tests of the `call_*array*` functions: order, arguments, callee-saved registers, stack alignment
- Unit tests of `_start`: program without libc (arrays, arguments, environment, globals, exit code)
- Unit tests of every `.inc` constant, callee-saved registers of `strlen` and `arraylen`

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

## [v0.2.0-pre] - 2026-12-09
### Changed
- NASM include folders of the library sources, workflow cache keys with the `.inc` files

### Added
- `_start`: entry point without libc (argc, argv, envp, auxv given to `main`, init / fini arrays, `exit_group`)
- `strlen` and `arraylen` (items of any size, ended by an all-zero item), `-1` (`KO`) on error
- Include files `libasmatic/error/define.inc` (`OK`, `KO`) and `libasmatic/system/call.inc` (system call numbers)

### Removed
- C header `libasmatic/asmatic.h` and `asm_strlen` (replaced by `strlen`)

## [v0.1.0-pre] - 2026-12-08
### Added
- NASM x86-64 static library `libasmatic.a` built with CMake (`ASM_NASM`), C header `libasmatic/asmatic.h`
- `asm_strlen`: length of a C string (`0` for `NULL`)
- GoogleTest unit tests (Debug and AddressSanitizer), RPM / DEB / Arch packages (`-op`, `-db`, `-as`, `-dev`)
- Workflows: lint, unit tests, build, signed packages on `gh-pages`, GitHub release, docs

[pre-release]: https://github.com/TsukiNi22/libasmatic/compare/v0.11.0-pre...HEAD
[v0.11.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.10.0-pre...v0.11.0-pre
[v0.10.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.9.0-pre...v0.10.0-pre
[v0.9.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.8.0-pre...v0.9.0-pre
[v0.8.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.7.0-pre...v0.8.0-pre
[v0.7.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.6.0-pre...v0.7.0-pre
[v0.6.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.5.1-pre...v0.6.0-pre
[v0.5.1-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.5.0-pre...v0.5.1-pre
[v0.5.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.4.0-pre...v0.5.0-pre
[v0.4.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.3.0-pre...v0.4.0-pre
[v0.3.0-pre]: https://github.com/TsukiNi22/libasmatic/compare/v0.2.0-pre...v0.3.0-pre
[v0.2.0-pre]: https://github.com/TsukiNi22/libasmatic/releases/tag/v0.2.0-pre
[v0.1.0-pre]: https://github.com/TsukiNi22/libasmatic/releases/tag/v0.1.0-pre

---
