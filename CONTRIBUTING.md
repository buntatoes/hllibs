# Contributing to hllibs

`hllibs` is the library collection for the **H** programming language. Each package lives in its own top-level directory with an `h.toml` manifest, `Makefile`, `README.md`, `src/` sources, and `tests/`.

## Prerequisites

Install the H toolchain (`hlc` and `hlcheck`) from [buntatoes/h-lang](https://github.com/buntatoes/h-lang). A C compiler and `make` are needed for `make test-c`.

Some package test suites dynamically probe system libraries (`libsqlite3`, `libfreetype`, a Vulkan loader/driver, OpenSSL, or zlib). On Linux, `mesa-vulkan-drivers` (lavapipe) is enough to run the GPU tests without hardware Vulkan.

## Building and testing

Run checks from the repository root:

```sh
hlcheck .
make test
make test-c
make clean
```

To test a single package while working on it:

```sh
make -C <pkg> test
```

Or run `hlc test` directly inside the package directory:

```sh
cd <pkg>
hlc test -I src tests/
```

For packages with OS-specific code (`hlev`, `hlwin`, `hl_datetime`, `hl_gamepad`, `hl_tui`, `hl_sqlite`, `hl_audio`, `hl_nogc_io`), cross-compile checks with `hlc -c --target <triple> -I <pkg>/src <pkg>/src/lib.hln` help catch platform regressions across FreeBSD, macOS, and Windows.

## Package conventions

- Keep package code pure H where practical, matching the existing module layout (`src/lib.hln` entry point, `tests/` test files, and `man/man3/<pkg>.3` when applicable).
- Respect `@[nogc]` and `--no-gc` contracts in packages or modules that provide them.
- Add tests for new behavior and regression tests for bug fixes.
- When adding a new package, include `h.toml`, `Makefile`, `LICENSE`, `README.md`, `src/`, and `tests/`, and add the package directory to `PACKAGES` in the root `Makefile`.
- Keep the root `README.md` static; document user-visible changes under `## [Unreleased]` in [CHANGELOG.md](CHANGELOG.md).

## Licensing

This repository is licensed under the [Apache License 2.0](LICENSE), with `hlgpu` licensed under the [BSD 3-Clause License](hlgpu/LICENSE).

Contributions are submitted under the license of the repository or package being modified (Apache License 2.0, Section 5, Submission of Contributions; or BSD 3-Clause for `hlgpu`). No separate contributor license agreement is required.

`hllibs` stays strictly OSI-permissive so downstream commercial and open-source projects can use any package freely. All contributions, new packages, and optional dependencies must be OSI-permissive (Apache-2.0, MIT, BSD-2-Clause, BSD-3-Clause, ISC, Zlib, or Unlicense). Do not add copyleft (GPL, LGPL, AGPL), source-available (SSPL, BSL), noncommercial, or proprietary code or dependencies.

## Pull requests

- Keep each pull request focused on one change.
- Say what changed and which test commands you ran.
- Preserve existing platform backends and public APIs unless a breaking change was agreed beforehand.
- Do not include personal names, home directory paths, email addresses, hostnames, private IP addresses, or credentials in code, tests, docs, or commit messages.
- Write concise commit messages explaining why the change was made.
- Keep discussions constructive and respectful.
