# Decisiones, propuestas y cuestiones pendientes

## Decisiones adoptadas

- **DECIDIDO:** sistema operativo independiente, x86-64, arranque UEFI mediante Limine y kernel monolítico inicialmente single-tasking.
- **DECIDIDO:** CLI propia y un usuario principal, sin permisos POSIX. Un superusuario adicional queda aplazado; se puede estudiar un modo de mantenimiento/recuperación.
- **DECIDIDO:** almacenamiento dedicado a Autarsys; no montar sistemas de archivos externos de propósito general. FAT32 solo para la ESP.
- **DECIDIDO:** AFS será propio (nombre provisional). El cifrado será una capa separada; formato propio no significa cifrado.
- **DECIDIDO:** no depender del kernel Linux. Reutilizar bibliotecas especializadas si su licencia e integración freestanding son adecuadas.
- **DECIDIDO:** un Live inicial puede leer una imagen en RAM. Persistencia USB requiere drivers USB host, almacenamiento masivo y acceso a bloques.
- **DECIDIDO:** la interfaz gráfica usa Autarsys Mono 5×8 y códigos internos de 7 bits; texto C convencional pasa por conversión UTF-8 y códigos directos quedan disponibles para futuros drivers de entrada. Los índices 126–127 representan MIDDLE_DOT y TILDE. La terminal usa una paleta fija de 8 índices RGB, fondo negro y primer plano seleccionable. Cada píxel lógico se escala 2× al framebuffer físico. La resolución provisional de arranque es 1200×720×32.
- **DECIDIDO:** la recepción inicial usa IRQ1 mediante PIC 8259 remapeado y controlador PS/2/i8042 virtual, con traducción a Set 1. La IRQ almacena bytes en cola; el decodificador y los mapas corren fuera de la interrupción. GDT propia, APIC y otras interfaces de teclado siguen fuera de alcance.
- **DECIDIDO:** Set 1 se decodifica a identificadores físicos antes de aplicar el mapa; los mapas ES/US producen eventos con puntos de código Unicode. ES es el mapa predeterminado. Alt izquierdo y AltGr derecho mantienen estados distintos y comparten el nivel alternativo; Ctrl y Shift de ambos lados son equivalentes. Shift+Enter añade un LF al bloque editable sin someterlo; Enter confirma el bloque para despacho secuencial.

## Propuestas existentes

- **PROPUESTO:** bloques lógicos de 4096 bytes, superblocks duplicados, bitmap, nodos/directorios y journaling o copy-on-write; nada de esto está implementado ni cerrado. Ver [STORAGE_DESIGN.md](STORAGE_DESIGN.md).
- **PROPUESTO:** comenzar el almacenamiento con VirtIO-blk en QEMU; el driver y la API aún no existen.
- **PROPUESTO:** evaluar Monocypher para criptografía; no está integrada.

## Pendiente de decisión

- **PENDIENTE DE DECISIÓN:** variante exacta de AFS, layout binario, límites, recuperación, consistencia y compatibilidad de versiones.
- **PENDIENTE DE DECISIÓN:** hardware real de almacenamiento (NVMe/AHCI), teclado y soporte USB.
- **PENDIENTE DE DECISIÓN:** alcance y prioridad de audio/música, beep, control de brillo/volumen, logo, identidad de usuario y restauración.
- **PENDIENTE DE DECISIÓN:** requisitos de seguridad y recuperación de contraseña/clave, fuente de aleatoriedad y biblioteca criptográfica final.
- **PENDIENTE DE DECISIÓN:** compilador cruzado objetivo. Aunque se contempla GCC Cross-Compiler, el Makefile usa `CC ?= gcc` (el `CC=cc` integrado de GNU Make también puede prevalecer); no fija prefijo cruzado.

## Incidencia de ejecución

Se informó previamente que `make run-uefi` no encontraba `/usr/share/OVMF/OVMF_CODE_4M.fd`. En esta auditoría el archivo existe en esa ruta, pero no se ejecutó `make run-uefi`; por ello la incidencia histórica permanece **PENDIENTE DE VERIFICACIÓN**, no se declara resuelta.
