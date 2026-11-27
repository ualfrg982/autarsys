# Registro de desarrollo

## Inicio de documentación permanente

- **Estado Git observado:** rama `main`, un commit por delante de `origin/main`; árbol de trabajo limpio. El commit local existente cambia a ejecutable `scripts/install-deps-wsl.sh`; se preservó.
- **Auditoría:** inspeccionados archivos del repositorio, código C y cabeceras de Autarsys, README, Makefile, linker, configuración Limine y documentación.
- **IMPLEMENTADO según el código:** entrada Limine base revision 3, validación de framebuffer RGB 32 bpp, renderizado de texto mediante fuente 5x7, terminal framebuffer estática, diagnóstico COM1 y primitivas básicas de memoria/string.
- **Límite observado:** tras imprimir `autarsys>`, `kmain` ejecuta `cli; hlt` indefinidamente. No hay teclado, shell ni comandos.
- **Ausencias constatadas:** GDT/IDT propias, excepciones, interrupciones, timer, gestión de memoria, VFS, AFS, capa de bloques, almacenamiento, cifrado y drivers funcionales para teclado/USB/audio.
- **Build y ejecución:** no se ejecutó compilación, suite de pruebas ni QEMU durante este registro. El repositorio no define suite u objetivo de pruebas automatizadas.
- **OVMF:** se informó de fallo previo buscando `/usr/share/OVMF/OVMF_CODE_4M.fd`. El archivo estaba presente al auditar, pero no se reprodujo el objetivo; estado pendiente de verificación.

Este registro inicial refleja inspección estática y no afirma que el kernel compile o arranque correctamente.
