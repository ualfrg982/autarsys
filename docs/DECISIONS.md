# Decisiones, propuestas y cuestiones pendientes

## Decisiones adoptadas

- **DECIDIDO:** sistema operativo independiente, x86-64, arranque UEFI mediante Limine y kernel monolítico inicialmente single-tasking.
- **DECIDIDO:** CLI propia y un usuario principal, sin permisos POSIX. Un superusuario adicional queda aplazado; se puede estudiar un modo de mantenimiento/recuperación.
- **DECIDIDO:** almacenamiento dedicado a Autarsys; no montar sistemas de archivos externos de propósito general. FAT32 solo para la ESP.
- **DECIDIDO:** AFS será propio (nombre provisional). El cifrado será una capa separada; formato propio no significa cifrado.
- **DECIDIDO:** no depender del kernel Linux. Reutilizar bibliotecas especializadas si su licencia e integración freestanding son adecuadas.
- **DECIDIDO:** un Live inicial puede leer una imagen en RAM. Persistencia USB requiere drivers USB host, almacenamiento masivo y acceso a bloques.
- **DECIDIDO:** la interfaz gráfica usa Autarsys Mono 5×7 y códigos internos de 7 bits; texto C convencional pasa por conversión UTF-8 y códigos directos quedan disponibles para futuros drivers de entrada. La terminal usa una paleta fija de 8 índices RGB, fondo negro y primer plano seleccionable. Cada píxel lógico se escala 2× al framebuffer físico.
- **DECIDIDO:** la primera recepción de teclado usa IRQ1 mediante PIC 8259 remapeado y el controlador PS/2/i8042 virtual; el controlador traduce a Set 1 y el kernel almacena bytes sin decodificarlos. La arquitectura de interrupciones queda lista para ampliarse; GDT propia, APIC y otras interfaces de teclado siguen fuera de alcance.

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
