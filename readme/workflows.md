# Workflows

| Workflow | Role |
| -------- | ---- |
| `Dispatch (CI/CD)` | Every push of `main` / tag `v*` (not `*.md`, `*.txt`, `docs/` only): decides what runs |
| `Lint (CI)` | `shellcheck`, `actionlint` and `xstyle` (refuses a `major` issue) |
| `Unit Tests (CI)` | GoogleTest in Debug, then with AddressSanitizer (`unit-tests` image) |
| `Build (CI)` | Debug, Asan and Optimized builds, outputs checked (when no packages are built) |
| `Build - Packages (CI/CD)` | RPM / DEB / Arch packages, signed and published on `gh-pages` |
| `Release - GitHub (CD)` | GitHub release of a tag, notes from its `CHANGELOG.md` section, packages attached |
| `Docs - Pages (CD)` | Copies `docs/` (without its sources, `docs/site/`) on `gh-pages` (https://tsukini22.github.io/libasmatic/docs/) |
| `Sync Packages (CD)` | On `gh-pages`: rebuilds the repository metadata after a manual push |

The jobs run in `ghcr.io/tsukini22/ci` (with `nasm` since `ci:v2.5.0`), `unit-tests`, `package` and `git`.
An older `ci` image gets `nasm` installed by the `Check nasm` step.

> [!IMPORTANT]
> Requires the variable `RUNNER` and the secrets `GPG_PRIVATE_KEY` (base64), `GPG_KEY_ID`, `GPG_PASSPHRASE`.

> [!TIP]
> A commit containing `[ignore]` skips the whole CI.

Only the 5 last versions of each `-pre` package are kept in the package repository; every release is kept.
