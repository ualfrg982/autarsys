# Arquitectura

Las etiquetas indican estado del repositorio: **IMPLEMENTADO**, **PLANIFICADO**, **PROPUESTO** o **PENDIENTE DE DECISIÓN**.

## Base actual

- **IMPLEMENTADO:** kernel freestanding C x86-64 con `kmain`, enlazado en dirección higher-half mediante `linker.ld`.
- **IMPLEMENTADO:** solicitudes del protocolo Limine base revision 3 y framebuffer RGB32; salida UART COM1; fuente bitmap Autarsys Mono 5×7, codificación interna de 7 bits, conversión UTF-8, paleta lógica de 8 colores con fondo negro fijo y terminal escalada 2× sin scroll.
- **IMPLEMENTADO:** E/S x86 mediante puertos, IDT de 256 entradas y puertas de interrupción, PIC 8259 remapeado con IRQ inicialmente enmascaradas, IRQ1 del i8042 con traducción de Set 1 y cola SPSC fija de scancodes. Solo IRQ1 se habilita; el resto de vectores apunta a una parada segura.
- **IMPLEMENTADO:** primitivas locales `memset`, `memcpy`, `memmove`, `memcmp` y `strlen`.
- **NO IMPLEMENTADO:** GDT propia, gestión de excepciones/recuperación, temporizador y gestor de memoria. La IDT y la recepción IRQ1 están implementadas parcialmente; cualquier gestión más amplia de interrupciones sigue pendiente.

## Capas previstas

1. UEFI y Limine cargan el kernel ELF. La configuración actual solicita resolución 1024×768×32.
2. **IMPLEMENTADO PARCIALMENTE:** IDT, puertas por defecto seguras, PIC 8259 y recepción IRQ1. **PLANIFICADO:** GDT propia, excepciones, temporizador y memoria.
3. **IMPLEMENTADO PARCIALMENTE:** consola/framebuffer, Autarsys Mono y conversión UTF-8 a códigos Autarsys; la terminal usa índices de una paleta lógica de ocho colores, fondo negro y escala 2×. E/S x86 y teclado PS/2 reciben bytes Set 1 por IRQ1 y los guardan para el bucle principal; aún no hay decodificación a teclas/caracteres ni escritura en terminal. El framebuffer traduce colores RGB y opera en coordenadas físicas con el pitch de Limine. COM1 permanece independiente.
4. **PLANIFICADO:** API de bloques independiente de dispositivo.
5. **PLANIFICADO:** cifrado autenticado como capa independiente entre AFS y bloques.
6. **PLANIFICADO:** AFS, VFS y servicios de archivos/configuración/recuperación.
7. **PLANIFICADO:** shell que consume servicios/VFS; no accede directamente a hardware.

El detalle del almacenamiento está en [STORAGE_DESIGN.md](STORAGE_DESIGN.md); las restricciones de cuenta y seguridad, en [SECURITY_MODEL.md](SECURITY_MODEL.md). Los directorios `drivers/`, `system/` y `kernel/memory/` contienen notas de diseño, no drivers ni subsistemas funcionales.

## Interrupciones y teclado PS/2

`kernel/arch/x86_64/idt.c` carga 256 puertas de interrupción de 64 bits. Usa el selector CS activo heredado del entorno Limine (el repositorio aún no instala una GDT propia); los vectores no atendidos apuntan a `interrupt_default_entry`, que deshabilita interrupciones y se detiene. `interrupts.S` contiene la entrada IRQ1 y preserva registros generales, alinea la pila ABI, limpia DF e invoca C antes de `iretq`. El kernel se compila sin red zone, MMX ni SSE.

`pic.c` remapea el maestro a `0x20–0x27` y el esclavo a `0x28–0x2F`, enmascara inicialmente las 16 IRQ y envía EOI desde el manejador de teclado. Por ello IRQ1 corresponde al vector `0x21`. `ps2.c` configura el i8042 con esperas limitadas, habilita IRQ1 y traducción de Set 2 a Set 1; `keyboard.c` publica los bytes sin interpretarlos en una cola SPSC de 128 posiciones, descartando y contando los nuevos bytes cuando está llena. El consumidor consulta `keyboard_try_pop_scancode()`.

El arranque mantiene IF deshabilitado mientras crea IDT, PIC y cola; instala el vector, configura el controlador, desenmascara IRQ1 y habilita interrupciones solo tras éxito. El bucle consume bytes y los registra por COM1. No se decodifican teclas ni se escribe desde la IRQ en framebuffer/serial. La infraestructura usa el PIC legado y el controlador PS/2 de QEMU; no incluye GDT propia, APIC, USB HID, recuperación de excepciones ni control de concurrencia SMP.

La distribución de códigos, conversión y detalles de dibujo están en [CHARSET_AND_RENDERING.md](CHARSET_AND_RENDERING.md).
