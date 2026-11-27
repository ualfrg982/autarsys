# Autarsys - Development Instructions

## Project overview

Autarsys is a custom operating system developed
from scratch.

It is an educational, single-user operating system
with a command-line interface.

## Architecture

- CPU architecture: x86-64
- Boot protocol: Limine
- Firmware: UEFI
- Kernel: Monolithic
- Kernel language: C and x86-64 Assembly
- Initial execution model: Single-tasking
- Filesystem: Custom AutarsysFS (planned)
- FAT32: EFI boot partition only

## Development environment

- Host OS: Windows 10
- Development environment: Debian on WSL2
- Emulator: QEMU
- Compiler: GCC cross-compiler
- Build system: Make

## Design principles

- Keep the kernel modular.
- Avoid unnecessary dependencies.
- Do not depend on the Linux kernel.
- Do not assume POSIX compatibility.
- Keep hardware drivers independent
  from the shell.
- Keep the filesystem independent
  from the storage driver.
- Reuse external libraries when justified.

## Project restrictions

- Single user.
- No filesystem permissions initially.
- No multitasking initially.
- No graphical desktop.
- No external filesystem support planned.
- No networking planned.

## Development rules

- Inspect existing code before modifying it.
- Do not rewrite working modules unnecessarily.
- Explain significant architectural changes.
- Keep generated binaries out of Git.
- Preserve existing functionality.
- Test changes using QEMU whenever possible.
- Report compilation and test results.
- Never commit or push changes without
  explicit permission.

## Build commands

- make kernel
- make iso
- make run
- make run-uefi
