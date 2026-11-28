# Arquitectura

Las etiquetas indican estado del repositorio: **IMPLEMENTADO**, **PLANIFICADO**, **PROPUESTO** o **PENDIENTE DE DECISIÓN**.

## Base actual

- **IMPLEMENTADO:** kernel freestanding C x86-64 con `kmain`, enlazado en dirección higher-half mediante `linker.ld`.
- **IMPLEMENTADO:** solicitudes del protocolo Limine base revision 3 y framebuffer RGB32; salida UART COM1; fuente bitmap Autarsys Mono 5×7, codificación interna de 7 bits, conversión UTF-8, paleta lógica de 8 colores con fondo negro fijo y terminal escalada 2× sin scroll. La terminal acepta eventos Unicode de teclado, mantiene una línea editable de hasta 256 puntos de código y ofrece Backspace/Enter; todavía no ejecuta comandos.
- **IMPLEMENTADO:** E/S x86 mediante puertos, IDT de 256 entradas y puertas de interrupción, PIC 8259 remapeado con IRQ inicialmente enmascaradas, IRQ1 del i8042 con traducción de Set 1 y cola SPSC fija de scancodes. Solo IRQ1 se habilita; el resto de vectores apunta a una parada segura.
- **IMPLEMENTADO:** decodificador Set 1 independiente del mapa, estado de modificadores y mapas ES/US; el consumidor obtiene eventos Unicode de carácter, Enter o Backspace. La selección predeterminada es ES y el bucle normal los envía a la terminal.
- **IMPLEMENTADO:** primitivas locales `memset`, `memcpy`, `memmove`, `memcmp` y `strlen`.
- **NO IMPLEMENTADO:** GDT propia, gestión de excepciones/recuperación, temporizador y gestor de memoria. La IDT y la recepción IRQ1 están implementadas parcialmente; cualquier gestión más amplia de interrupciones sigue pendiente.

## Capas previstas

1. UEFI y Limine cargan el kernel ELF. La configuración actual solicita resolución 1024×768×32.
2. **IMPLEMENTADO PARCIALMENTE:** IDT, puertas por defecto seguras, PIC 8259 y recepción IRQ1. **PLANIFICADO:** GDT propia, excepciones, temporizador y memoria.
3. **IMPLEMENTADO PARCIALMENTE:** consola/framebuffer, Autarsys Mono y conversión UTF-8 a códigos Autarsys; la terminal usa índices de una paleta lógica de ocho colores, fondo negro y escala 2×. El teclado PS/2 recibe bytes Set 1, decodifica teclas físicas, y el bucle normal envía eventos Unicode ES/US a una línea editable de la terminal. Enter inicia la siguiente línea; Backspace borra dentro de la entrada actual, incluso al cruzar un ajuste visual. No hay scroll ni shell. El framebuffer traduce colores RGB y opera en coordenadas físicas con el pitch de Limine. COM1 conserva solo diagnósticos de arranque.
4. **PLANIFICADO:** API de bloques independiente de dispositivo.
5. **PLANIFICADO:** cifrado autenticado como capa independiente entre AFS y bloques.
6. **PLANIFICADO:** AFS, VFS y servicios de archivos/configuración/recuperación.
7. **PLANIFICADO:** shell que consume servicios/VFS; no accede directamente a hardware.

El detalle del almacenamiento está en [STORAGE_DESIGN.md](STORAGE_DESIGN.md); las restricciones de cuenta y seguridad, en [SECURITY_MODEL.md](SECURITY_MODEL.md). Los directorios `drivers/`, `system/` y `kernel/memory/` contienen notas de diseño, no drivers ni subsistemas funcionales.

## Interrupciones y teclado PS/2

`kernel/arch/x86_64/idt.c` carga 256 puertas de interrupción de 64 bits. Usa el selector CS activo heredado del entorno Limine (el repositorio aún no instala una GDT propia); los vectores no atendidos apuntan a `interrupt_default_entry`, que deshabilita interrupciones y se detiene. `interrupts.S` contiene la entrada IRQ1 y preserva registros generales, alinea la pila ABI, limpia DF e invoca C antes de `iretq`. El kernel se compila sin red zone, MMX ni SSE.

`pic.c` remapea el maestro a `0x20–0x27` y el esclavo a `0x28–0x2F`, enmascara inicialmente las 16 IRQ y envía EOI desde el manejador de teclado. Por ello IRQ1 corresponde al vector `0x21`. `ps2.c` configura el i8042 con esperas limitadas, habilita IRQ1 y traducción de Set 2 a Set 1; `keyboard.c` publica los bytes en una cola SPSC de 128 posiciones, descartando y contando los nuevos bytes cuando está llena. La API `keyboard_try_pop_scancode()` permanece como interfaz de bajo nivel; el consumidor normal usa `keyboard_try_get_event()` para decodificarlos.

El arranque mantiene IF deshabilitado mientras crea IDT, PIC y cola; instala el vector, configura el controlador, desenmascara IRQ1 y habilita interrupciones solo tras éxito. La IRQ únicamente introduce bytes en la cola; en contexto normal, `keyboard_try_get_event()` consume esos bytes, decodifica Set 1, actualiza modificadores y aplica el mapa configurado. COM1 informa eventos como `U+00F1`, `ENTER` o `BACKSPACE`; no se escribe desde la IRQ ni desde este diagnóstico en framebuffer. El decodificador consume Pause (`E1`) y Print Screen (`E0` con bytes falsos de Shift) sin cambiar modificadores. El mapa ES usa `ñ/Ñ` y `ç/Ç`; teclas muertas, AltGr, navegación y keypad extendido no generan eventos. No incluye GDT propia, APIC, USB HID, recuperación de excepciones ni control de concurrencia SMP.

Los límites y el formato de esos eventos están en `include/autarsys/keyboard.h`; identificadores físicos, parser y mapas están separados en `keycodes.h`, `scancode_set1.h`, `keymap.h`, `kernel/input/scancode_set1.c` y `kernel/input/keymap.c`. `include/autarsys/config.h` selecciona ES por defecto; US puede elegirse ahí al compilar. Los eventos contienen puntos de código Unicode `uint32_t`, todavía independientes de los códigos internos de Autarsys Mono.

`terminal_input_character()` reutiliza la conversión compartida de `charset.c`, conserva el punto Unicode en un búfer fijo configurable (`AUTARSYS_TERMINAL_INPUT_CAPACITY`, 256 por defecto) y dibuja solo si existe mapeo. Backspace descuenta un punto/celda y borra la celda entera; Enter y el ajuste visual mantienen estados distintos. Al limpiar automáticamente la pantalla al final vertical, se vacía también la entrada editable. La terminal no conserva un framebuffer de celdas ni historial; no hay prompt nuevo automático tras Enter.

La distribución de códigos, conversión y detalles de dibujo están en [CHARSET_AND_RENDERING.md](CHARSET_AND_RENDERING.md).
