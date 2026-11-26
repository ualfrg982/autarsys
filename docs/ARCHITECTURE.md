# Diseño técnico inicial de Autarsys

## Decisiones adoptadas

- Arquitectura: x86-64.
- Firmware de destino: UEFI.
- Bootloader: Limine; Autarsys no implementará su propio bootloader.
- Protocolo: Limine Boot Protocol, base revision 3.
- Kernel: monolítico y sencillo; sin multitarea ni procesos en la primera versión.
- Lenguaje: C freestanding; ensamblador x86-64 solo para rutinas que lo necesiten.
- Interfaz: CLI propia sobre framebuffer.
- Usuario: uno. No se implementarán UID/GID ni permisos tradicionales.
- Sistema de archivos de datos: AutarsysFS (AFS), formato propio aún por diseñar e implementar.
- FAT32: únicamente en la EFI System Partition para el arranque UEFI, no como sistema de archivos principal.
- Almacenamiento permitido: volumen dedicado a Autarsys. No habrá automontaje de discos ajenos.
- Cifrado: capa independiente entre AFS y el controlador de bloques; se implementará después de validar el acceso a disco.

## Capas

1. Firmware UEFI -> partición EFI FAT32 -> Limine -> kernel ELF.
2. Kernel: CPU, memoria, excepciones, interrupciones y temporizador.
3. Drivers: framebuffer, teclado, PCI, controlador de almacenamiento, USB y, posteriormente, audio.
4. Capa de bloques: interfaz `read_blocks` / `write_blocks` / `flush` para dispositivos compatibles.
5. Capa criptográfica: cifrado y autenticación del volumen AFS (futuro).
6. AFS: superblock, bitmap de bloques, nodos, directorios, extents y mecanismo de recuperación.
7. VFS: API de rutas, archivos y directorios independiente del formato.
8. Servicios: configuración, usuario único, inicio de sesión, energía y recuperación.
9. Shell: parser, comandos y editor de texto.

## Modelo de usuario

Autarsys tendrá una única cuenta local. Como no habrá procesos independientes ni usuarios concurrentes, no hacen falta permisos POSIX. Un comando de la shell opera con los privilegios del propio sistema.

No se añadirá un segundo usuario `root` por ahora: en un kernel monolítico sin separación de privilegios no constituiría una frontera de seguridad real. Para desarrollo habrá compilaciones `DEBUG`, mensajes serie y, si se necesita, un modo de mantenimiento/recuperación separado de la sesión normal.

## Reglas de dependencias

- La shell nunca accede directamente a registros de hardware.
- Los comandos utilizan servicios y VFS.
- El VFS no conoce detalles de PCI, SATA, NVMe o USB.
- AFS no conoce si los bloques proceden de SSD, USB o una imagen de disco de QEMU.
- La capa criptográfica recibe y entrega bloques; no decide la semántica de archivos.
- Las bibliotecas externas quedan encapsuladas detrás de adaptadores propios.

## Hito 0.1 incluido

- Entrada del kernel mediante Limine.
- Comprobación de la revisión del protocolo.
- Solicitud y validación de framebuffer RGB de 32 bpp.
- Renderizador básico, fuente 5x7 y terminal mínima.
- Diagnóstico por puerto serie COM1.

## Limitaciones deliberadas

Todavía no hay IDT propia, gestión completa de memoria, teclado, shell real, VFS, AFS, cifrado, USB, NVMe/AHCI, audio ni ACPI. El prompt de pantalla no acepta entrada.
