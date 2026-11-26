# Entorno de desarrollo en Windows 10

## Recomendación

Usar WSL 2 con Ubuntu para compilar, ejecutar Make, generar la ISO y utilizar herramientas GNU. El kernel de Autarsys sigue siendo propio; WSL/Ubuntu son solo el entorno anfitrión de desarrollo.

Comprueba la versión de Windows con `Win + R` -> `winver`.

- `wsl --install` requiere Windows 10 versión 2004 (build 19041) o posterior.
- En x64, WSL 2 también está documentado para Windows 10 versión 1903 con build 18362.1049 o posterior, aunque es preferible actualizar.
- WSLg para ejecutar QEMU gráfico requiere Windows 10 build 19044 o posterior y un controlador gráfico compatible.

En PowerShell como administrador:

```powershell
wsl --install -d Ubuntu
```

Reinicia si se solicita. Abre Ubuntu y crea el proyecto dentro del sistema de archivos de WSL, por ejemplo `~/src/autarsys`.

## Paquetes

```bash
sudo apt update
sudo apt install -y build-essential gcc binutils make nasm git curl xorriso \
    qemu-system-x86 ovmf gdb mtools python3
```

También puedes ejecutar `./scripts/install-deps-wsl.sh` desde el proyecto.

## Compilar y ejecutar

```bash
make clean
make kernel
make iso
make run-uefi
```

Si WSLg no está disponible, se puede:

- Usar una compilación de QEMU para Windows para mostrar la VM, o
- Ejecutar QEMU sin ventana (`-display none`) y usar los mensajes por COM1 para depurar la fase inicial.

## Nota de soporte de Windows

Windows 10 llegó al fin del soporte general el 14 de octubre de 2025. En noviembre de 2026 sigue siendo posible usarlo como anfitrión de desarrollo, pero conviene estar en un programa ESU o utilizar una versión de Windows que siga recibiendo actualizaciones de seguridad.
