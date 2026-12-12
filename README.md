# Hybrid Coverage-Guided Fuzzer & Concolic Engine

A phased defensive QA project for exploring coverage-guided fuzzing and
concolic execution against small, repository-owned native parser fixtures.

> **Current status:** Phase 1 scaffolding and synthetic C targets are in place.
> The Rust fuzzer, Python concolic engine, crash triage, and unified CLI are not
> implemented yet. This repository does not currently perform fuzzing.

The C fixtures intentionally contain memory-safety bugs for controlled testing.
They are not production examples. Run them only in an isolated environment and
only with inputs you intend to test.

## What’s in the repository

| Path | Purpose | Status |
| --- | --- | --- |
| `fuzzer-core/` | Rust workspace crate for the future fuzzer | Scaffold |
| `concolic-engine/` | Python package metadata for angr and Z3 | Scaffold |
| `triage/` | Planned crash triage and minimization | Scaffold |
| `cli/` | Planned unified command-line interface | Scaffold |
| `targets/` | Small, intentionally vulnerable C parser fixtures | Implemented |

## Prerequisites

- macOS or Linux
- A C compiler and `make` (Clang/GCC; Xcode Command Line Tools on macOS)
- Rust 1.85 or newer (edition 2024)
- Python 3.10 or newer

Python dependencies are not needed to build or test the Phase 1 fixtures.
The concolic package declares `angr` and `z3-solver` for a later phase.

## Get the source

```sh
git clone https://github.com/Manas2268/Concolic-execution-and-coverage-guided-fuzzer-for-native-binaries.git
cd Concolic-execution-and-coverage-guided-fuzzer-for-native-binaries
```

## Build and test

Build both C targets:

```sh
make -C targets
```

Run the smoke tests. They provide valid samples and check that each target
accepts them:

```sh
make -C targets test
```

Run the Rust workspace tests:

```sh
cargo test --workspace
```

The generated target binaries are written to `targets/bin/` and are ignored by
Git. Remove them with:

```sh
make -C targets clean
```

## Optional: install the Python package dependencies

This installs the declared concolic-engine dependencies. The engine is not
implemented in the current phase, so this is not required for the build or
smoke tests above.

```sh
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install -e ./concolic-engine
```

## Synthetic target formats

- **`01_magic_header`**: four-byte `HYBR` magic, a little-endian 16-bit payload
  length, then the payload. The fixture intentionally fails to validate the
  declared length against the bytes received.
- **`02_checksum_parser`**: one-byte payload length, one-byte XOR checksum,
  then the payload. The fixture intentionally copies accepted payloads into a
  smaller fixed-size destination.

The smoke test creates valid inputs in memory; no seed files are required.

## Publish changes from this checkout

The `origin` remote is already configured for this repository. After reviewing
your changes, stage, commit, and push them with:

```sh
git status
git add .gitignore Cargo.lock Cargo.toml README.md cli concolic-engine fuzzer-core targets triage
git commit -m "Add Phase 1 project scaffold and parser fixtures"
git push -u origin main
```

Review the staged file list before committing. Do not commit generated binaries,
crash samples, or other sensitive or unintended files.

## Roadmap

Implementation will continue in phases: coverage-guided mutation and
instrumentation, concolic exploration and corpus feedback, crash triage and
minimization, then the unified CLI. Future execution support is intended for
the repository-owned synthetic targets and authorized defensive QA.
