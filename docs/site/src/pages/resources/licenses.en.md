+++
title = "Licenses"
summary = "The license of libasmatic and of the tools shipped in bin/."
section = "resources"
order = 30
keywords = "license mit gpl bsd nasm ld binutils"
+++

## libasmatic {#libasmatic}

[MIT](https://github.com/TsukiNi22/libasmatic/blob/main/LICENSE). The library depends on nothing.

## Tools of bin/ {#bin}

The repository ships static binaries to assemble and link. They are not part of the library and keep their own license, in [`bin/licenses/`](https://github.com/TsukiNi22/libasmatic/tree/main/bin/licenses).

| Tool | License |
|---|---|
| `nasm` 3.02 | BSD-2-Clause |
| `ld` (GNU Binutils 2.46.1) | GPL-3.0 |
| glibc (in `ld`) | LGPL-2.1 |
| libiberty (in `ld`) | LGPL-2.0 |
| zlib (in `ld`) | Zlib |
