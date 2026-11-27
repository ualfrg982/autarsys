#!/usr/bin/env bash
set -euo pipefail

if ! grep -qi microsoft /proc/version 2>/dev/null; then
    echo "Aviso: este script está pensado para Ubuntu ejecutándose en WSL." >&2
fi

sudo apt-get update
sudo apt-get install -y \
    build-essential gcc binutils make nasm git curl xorriso \
    qemu-system-x86 ovmf gdb mtools python3

echo
 echo "Dependencias instaladas. Comprueba con: gcc --version; qemu-system-x86_64 --version"
