# Entorno de desarrollo

## Plataforma objetivo del anfitrión

**PLANIFICADO:** Windows 10 como anfitrión, Debian en WSL2 y Codex CLI ejecutado dentro de Debian. Mantén el repositorio en el filesystem Linux, por ejemplo `~/src/autarsys`, para evitar trabajar bajo `/mnt/c`.

Herramientas previstas: GCC, Binutils, NASM, Make, QEMU, GDB y Git. El script `scripts/install-deps-wsl.sh` instala con `apt-get` `build-essential`, GCC, Binutils, NASM, Make, Git, curl, xorriso, QEMU, OVMF, GDB, mtools y Python 3. El script usa `sudo`; ejecútalo manualmente solo si quieres instalar paquetes. Esta documentación no lo ejecutó.

## Compilador real del Makefile

El Makefile contiene `CC ?= gcc` y `HOST_CC ?= cc`. GNU Make ya define `CC=cc` por defecto, por lo que la asignación `?=` normalmente conserva `cc`; puede elegirse con `make CC=gcc`. El Makefile no fija un prefijo ni invoca automáticamente un GCC cross-compiler. Usa flags x86-64 freestanding, no PIE, sin red zone ni SSE.

## Comandos disponibles

- `make kernel`: compila y enlaza `build/autarsys.elf`.
- `make iso`: crea `build/autarsys.iso`; requiere curl, tar, xorriso y descarga Limine v12.9.6 si no está en `build/`.
- `make run`: ejecuta la ISO en QEMU con opciones BIOS predeterminadas.
- `make run-uefi`: ejecuta `qemu-system-x86_64` con OVMF; configura `OVMF_CODE` o `OVMF_VARS_TEMPLATE` si es necesario. Este target no usa la variable `QEMU`.
- `make check-tools`: verifica compilador y herramientas base (`make`, `curl`, `tar`, `xorriso`).
- `make help`: muestra targets; `make clean` elimina `build/`.

No hay comandos de test definidos. No se afirma que esos comandos hayan sido ejecutados o validados.

## Incidencia OVMF

Se reportó que `make run-uefi` no encontraba `/usr/share/OVMF/OVMF_CODE_4M.fd`. La ruta y el archivo existen en el entorno inspeccionado actualmente, pero el target no se ejecutó: resultado **PENDIENTE DE VERIFICACIÓN**. Si falla, inspecciona `make -pn`/las variables de Make y pasa `OVMF_CODE=/ruta/al/OVMF_CODE.fd` según las rutas que realmente existan.
