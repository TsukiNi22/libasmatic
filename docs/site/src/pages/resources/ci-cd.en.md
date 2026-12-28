+++
title = "CI / CD"
summary = "What runs on GitHub when a commit or a tag is pushed, and how a version is published."
section = "resources"
order = 20
keywords = "ci cd github actions workflow release pre-release tag packages lint unit tests pages"
+++

## Workflows {#workflows}

| Workflow | Role |
|---|---|
| `Dispatch (CI/CD)` | Every push of `main` or tag `v*`: decides what runs |
| `Lint (CI)` | `shellcheck`, `actionlint` and `xstyle` |
| `Unit Tests (CI)` | GoogleTest in Debug, then with AddressSanitizer |
| `Build (CI)` | Debug, Asan and Optimized builds |
| `Build - Packages (CI/CD)` | RPM / DEB / Arch packages, signed and published |
| `Release - GitHub (CD)` | GitHub release of a tag, notes from the [changelog](page:changelog) |
| `Docs - Pages (CD)` | Publishes this site |

A commit that contains `[ignore]` skips everything.

## Publish a version {#publish}

| Pushed | Published |
|---|---|
| Tag `vX.Y.Z-<suffix>`, or a commit with `[build]` | The `-pre` packages |
| Tag `vX.Y.Z` | The stable packages and the GitHub release |

The version of the tag is the one of `project(... VERSION X.Y.Z)` in `CMakeLists.txt`, with its section in `CHANGELOG.md`.
