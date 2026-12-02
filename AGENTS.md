# Repository Guidelines

## Project Overview

Autarsys is a standalone, educational x86-64 operating system, not a Linux distribution. Its intended design is a single-user, monolithic kernel with a command-line interface. Treat documented future work as planned, not implemented.

## Before Making Changes

Inspect the relevant source and current Git status first. Read [PROJECT.md](docs/PROJECT.md) for scope, [ARCHITECTURE.md](docs/ARCHITECTURE.md) for module boundaries, [DECISIONS.md](docs/DECISIONS.md) for constraints, and [ROADMAP.md](docs/ROADMAP.md) for implementation status. For storage, security, or WSL setup, also consult `docs/STORAGE_DESIGN.md`, `docs/SECURITY_MODEL.md`, or `docs/ENVIRONMENT.md`. Keep these documents aligned with actual code.

Before adding or changing console commands, read [COMMANDS.md](docs/COMMANDS.md) and [COMMAND_DEVELOPMENT.md](docs/COMMAND_DEVELOPMENT.md). Update the command guide when changes affect parser rules, registration, handler context/results, cancellation, terminal output, or prompt flow.

## Structure and Style

Kernel code is under `kernel/`, public kernel interfaces under `include/autarsys/`, boot configuration under `boot/`, and planned drivers and system services under `drivers/` and `system/`. Keep hardware access out of shell code and filesystem formats independent of block drivers. C uses four-space indentation, lowercase `snake_case` names, and freestanding interfaces. Keep generated output in ignored `build/`.

## Build and Run

- `make kernel` builds `build/autarsys.elf`.
- `make iso` builds the bootable ISO and may download/build Limine.
- `make run` launches the ISO in QEMU using the configured default machine options.
- `make run-uefi` launches with OVMF; set `OVMF_CODE` if auto-detection fails.
- `make check-tools` checks basic host tools; `make help` lists targets.

There is no automated test suite or test target currently. Report only builds and emulator runs actually performed. Read `Makefile` before relying on toolchain details; its default compiler setting and supported commands are authoritative.

## Change and Safety Rules

Preserve existing user changes. Do not use physical disks for experiments; use QEMU images when storage support exists. Do not add Linux-kernel dependencies. Never commit or push unless explicitly requested. Document significant design changes and update the relevant roadmap status.
