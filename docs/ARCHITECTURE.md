# Arquitectura

Las etiquetas indican estado del repositorio: **IMPLEMENTADO**, **PLANIFICADO**, **PROPUESTO** o **PENDIENTE DE DECISIÓN**.

## Base actual

- **IMPLEMENTADO:** kernel freestanding C x86-64 con `kmain`, enlazado en dirección higher-half mediante `linker.ld`.
- **IMPLEMENTADO:** solicitudes del protocolo Limine base revision 3 y framebuffer; salida UART COM1; renderizador framebuffer RGB 32 bpp, fuente bitmap Autarsys Mono 5×7, codificación interna de 7 bits, conversión de texto UTF-8 y terminal escalada 4× sin scroll.
- **IMPLEMENTADO:** primitivas locales `memset`, `memcpy`, `memmove`, `memcmp` y `strlen`.
- **NO IMPLEMENTADO:** ensamblador propio, GDT/IDT, excepciones, interrupciones, temporizador o gestor de memoria. Cualquier mención a ellos es trabajo futuro.

## Capas previstas

1. UEFI y Limine cargan el kernel ELF. La configuración actual solicita resolución 1024×768×32.
2. **PLANIFICADO:** base x86-64 (GDT/IDT, excepciones, interrupciones y memoria).
3. **IMPLEMENTADO PARCIALMENTE:** consola/framebuffer, Autarsys Mono y conversión UTF-8 a códigos Autarsys; framebuffer opera en coordenadas físicas y la interfaz usa factor global 4×. COM1 permanece independiente. **PLANIFICADO:** teclado y otros controladores en `drivers/`.
4. **PLANIFICADO:** API de bloques independiente de dispositivo.
5. **PLANIFICADO:** cifrado autenticado como capa independiente entre AFS y bloques.
6. **PLANIFICADO:** AFS, VFS y servicios de archivos/configuración/recuperación.
7. **PLANIFICADO:** shell que consume servicios/VFS; no accede directamente a hardware.

El detalle del almacenamiento está en [STORAGE_DESIGN.md](STORAGE_DESIGN.md); las restricciones de cuenta y seguridad, en [SECURITY_MODEL.md](SECURITY_MODEL.md). Los directorios `drivers/`, `system/` y `kernel/memory/` contienen notas de diseño, no drivers ni subsistemas funcionales.

La distribución de códigos, conversión y detalles de dibujo están en [CHARSET_AND_RENDERING.md](CHARSET_AND_RENDERING.md).
