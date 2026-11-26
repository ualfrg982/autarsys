# Dependencias externas

Las dependencias externas se limitarán a componentes cuyo coste o riesgo de reimplementación no compense. Cada integración debe fijar versión, licencia, origen, cambios locales, dependencias de libc/OS y un adaptador propio.

Candidatos:
- Limine: bootloader.
- Monocypher: posible biblioteca criptográfica (AEAD y Argon2); evaluar integración freestanding y fuente de aleatoriedad.
- QEMU, GDB, GCC/Binutils, NASM y xorriso: herramientas de desarrollo, no componentes del sistema instalado.

No se usará FatFs como sistema de archivos principal. AFS será propio.
