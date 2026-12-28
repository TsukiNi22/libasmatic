+++
title = "Licences"
summary = "La licence de libasmatic et celles des outils fournis dans bin/."
keywords = "licence mit gpl bsd nasm ld binutils"
+++

## libasmatic {#libasmatic}

[MIT](https://github.com/TsukiNi22/libasmatic/blob/main/LICENSE). La bibliothèque ne dépend de rien.

## Outils de bin/ {#bin}

Le dépôt fournit des binaires statiques pour assembler et lier. Ils ne font pas partie de la bibliothèque et gardent leur propre licence, dans [`bin/licenses/`](https://github.com/TsukiNi22/libasmatic/tree/main/bin/licenses).

| Outil | Licence |
|---|---|
| `nasm` 3.02 | BSD-2-Clause |
| `ld` (GNU Binutils 2.46.1) | GPL-3.0 |
| glibc (dans `ld`) | LGPL-2.1 |
| libiberty (dans `ld`) | LGPL-2.0 |
| zlib (dans `ld`) | Zlib |
