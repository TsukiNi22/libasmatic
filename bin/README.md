# bin

Minimal static toolchain of libasmatic: no shared object, runs on any x86-64 Linux kernel.
`nasm` assembles, `ld` links the objects: nothing else is needed (CMake uses `bin/nasm`, `-DCMAKE_ASM_NASM_COMPILER` wins).

| Binary | Version | Frozen on | Upstream source (sha256) | License |
| ------ | ------- | --------- | ------------------------ | ------- |
| `nasm` | `3.02` | 2026-12-12 | [nasm-3.02.tar.xz](https://www.nasm.us/pub/nasm/releasebuilds/3.02/nasm-3.02.tar.xz) (`87336eba...2f0d`) | [BSD-2-Clause](licenses/nasm-BSD-2-Clause) |
| `ld` | GNU Binutils `2.46.1` | 2026-12-12 | [binutils-2.46.1.tar.xz](https://ftp.gnu.org/gnu/binutils/binutils-2.46.1.tar.xz) (`e127a709...94e4`, GPG signed) | [GPL-3.0](licenses/binutils-GPL-3.0) |

Built on Fedora 44 (gcc `16.2.1`, glibc `2.43` linked statically), stripped.
`ld` also contains [glibc](licenses/glibc-LGPL-2.1), [libiberty](licenses/libiberty-LGPL-2.0) and [zlib](licenses/zlib-Zlib).

| Binary | Build (from the source above) |
| ------ | ----------------------------- |
| `nasm` | `./configure CFLAGS=-O2 LDFLAGS=-static && make nasm && strip nasm` |
| `ld` | `configure --disable-nls --disable-shared --enable-static --disable-gdb --disable-gdbserver --disable-sim --disable-gprofng --disable-gold --disable-plugins --disable-werror --disable-libctf --disable-jansson --without-zstd --without-debuginfod CFLAGS=-O2 CXXFLAGS=-O2`, `make configure-host`, `make all-ld LDFLAGS=-all-static`, `strip ld/ld-new` |
