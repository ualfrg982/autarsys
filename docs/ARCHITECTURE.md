# Arquitectura

Las etiquetas indican estado del repositorio: **IMPLEMENTADO**, **PLANIFICADO**, **PROPUESTO** o **PENDIENTE DE DECISIÓN**.

## Base actual

- **IMPLEMENTADO:** kernel freestanding C x86-64 con `kmain`, enlazado en dirección higher-half mediante `linker.ld`.
- **IMPLEMENTADO:** solicitudes Limine base revision 3 y framebuffer RGB32; COM1; fuente Autarsys Mono 5×7, charset interno de 7 bits, conversión UTF-8, paleta de ocho colores y terminal 2× con wrap y scroll. La terminal ofrece marcadores `<Autarsys>`, `<User>` y `<>`, acepta eventos Unicode ES/US y mantiene una línea editable de hasta 256 puntos. El submit entrega una copia Unicode al intérprete antes de mostrar la siguiente entrada. Parser y registro estático despachan nueve comandos integrados, incluidos `reboot`.
- **IMPLEMENTADO:** E/S x86 mediante puertos, IDT de 256 entradas y puertas de interrupción, PIC 8259 remapeado con IRQ inicialmente enmascaradas, IRQ1 del i8042 con traducción de Set 1 y cola SPSC fija de scancodes. Solo IRQ1 se habilita; el resto de vectores apunta a una parada segura.
- **IMPLEMENTADO:** decodificador Set 1 independiente del mapa, estado de Shift/Caps/Ctrl/Alt izquierdo/AltGr y mapas ES/US; el consumidor obtiene eventos Unicode, Enter, Backspace o Escape. Incluye niveles AltGr, tecla ISO adicional ES y composición acotada de acento agudo/diéresis. La selección predeterminada es ES.
- **IMPLEMENTADO:** primitivas locales `memset`, `memcpy`, `memmove`, `memcmp` y `strlen`.
- **NO IMPLEMENTADO:** GDT propia, gestión de excepciones/recuperación, temporizador y gestor de memoria. La IDT y la recepción IRQ1 están implementadas parcialmente; cualquier gestión más amplia de interrupciones sigue pendiente.

## Capas previstas

1. UEFI y Limine cargan el kernel ELF. La configuración actual solicita resolución 1024×768×32.
2. **IMPLEMENTADO PARCIALMENTE:** IDT, puertas por defecto seguras, PIC 8259 y recepción IRQ1. **PLANIFICADO:** GDT propia, excepciones, temporizador y memoria.
3. **IMPLEMENTADO PARCIALMENTE:** consola/framebuffer, fuente/charset, entrada PS/2 Unicode, edición/scroll y marcadores. Enter entrega la línea al intérprete antes de abrir otra. Parser y registro estático central despachan nueve built-ins desde `kernel/command/builtin/`; `help` consulta los metadatos registrados y `info` reutiliza el banner compartido. El intérprete mantiene los errores genéricos. No hay shell completa, historial ni scrollback. Framebuffer RGB32 usa coordenadas físicas y pitch de Limine; COM1 conserva diagnósticos de arranque.
4. **PLANIFICADO:** API de bloques independiente de dispositivo.
5. **PLANIFICADO:** cifrado autenticado como capa independiente entre AFS y bloques.
6. **PLANIFICADO:** AFS, VFS y servicios de archivos/configuración/recuperación.
7. **PLANIFICADO:** shell que consume servicios/VFS; no accede directamente a hardware.

El detalle del almacenamiento está en [STORAGE_DESIGN.md](STORAGE_DESIGN.md); las restricciones de cuenta y seguridad, en [SECURITY_MODEL.md](SECURITY_MODEL.md). Los directorios `drivers/`, `system/` y `kernel/memory/` contienen notas de diseño, no drivers ni subsistemas funcionales.

## Interrupciones y teclado PS/2

`kernel/arch/x86_64/idt.c` carga 256 puertas de interrupción de 64 bits. Usa el selector CS activo heredado del entorno Limine (el repositorio aún no instala una GDT propia); los vectores no atendidos apuntan a `interrupt_default_entry`, que deshabilita interrupciones y se detiene. `interrupts.S` contiene la entrada IRQ1 y preserva registros generales, alinea la pila ABI, limpia DF e invoca C antes de `iretq`. El kernel se compila sin red zone, MMX ni SSE.

`pic.c` remapea el maestro a `0x20–0x27` y el esclavo a `0x28–0x2F`, enmascara inicialmente las 16 IRQ y envía EOI desde el manejador de teclado. Por ello IRQ1 corresponde al vector `0x21`. `ps2.c` configura el i8042 con esperas limitadas, habilita IRQ1 y traducción de Set 2 a Set 1; `keyboard.c` publica los bytes en una cola SPSC de 128 posiciones, descartando y contando los nuevos bytes cuando está llena. La API `keyboard_try_pop_scancode()` permanece como interfaz de bajo nivel; el consumidor normal usa `keyboard_try_get_event()` para decodificarlos.

El arranque mantiene IF deshabilitado mientras crea IDT, PIC y cola; instala el vector, configura el controlador, desenmascara IRQ1 y habilita interrupciones solo tras éxito. La IRQ únicamente introduce bytes en la cola; en contexto normal, `keyboard_try_get_event()` consume esos bytes, decodifica Set 1, actualiza modificadores y aplica el mapa configurado. Shift/Caps usan XOR en letras; Alt izquierdo y AltGr derecho (`E0 38`) se conservan como estados distintos, pero ambos seleccionan el nivel Alt compartido. Ctrl izquierdo/derecho y Shift izquierdo/derecho se agregan en estados lógicos equivalentes. Shift+Enter añade un LF al búfer de entrada y avanza a otra línea lógica sin confirmar; Enter sin Shift entrega el bloque de líneas al intérprete. Las teclas muertas admiten solo vocales con agudo y `ü/Ü`. Escape produce un evento que el bucle ignora durante la entrada normal. Durante un comando, el callback de cancelación consume eventos de teclado en el mismo contexto normal: Escape solicita parar y el resto se descarta. Los manejadores consultan cooperativamente el contexto; el intérprete muestra el mensaje de interrupción. El decodificador consume Pause (`E1`) y Print Screen (`E0` con bytes falsos de Shift) sin cambiar modificadores. No incluye GDT propia, APIC, USB HID, recuperación de excepciones ni control de concurrencia SMP.

Los límites y el formato de esos eventos están en `include/autarsys/keyboard.h`; identificadores físicos, parser y mapas están separados en `keycodes.h`, `scancode_set1.h`, `keymap.h`, `kernel/input/scancode_set1.c` y `kernel/input/keymap.c`. `include/autarsys/config.h` selecciona ES por defecto; US puede elegirse ahí al compilar. Los eventos contienen puntos de código Unicode `uint32_t`, todavía independientes de los códigos internos de Autarsys Mono.

`terminal_input_character()` reutiliza la conversión compartida de `charset.c` y conserva cada punto Unicode y su posición de celda en arreglos fijos (`AUTARSYS_TERMINAL_INPUT_CAPACITY`, 256 por defecto). El cursor usa wrap pendiente para utilizar la última columna sin saltos extra con Enter. El ajuste visual no crea línea lógica; LF/Enter sí. Al necesitar una fila fuera del borde inferior, el framebuffer desplaza el contenido visible una altura física de celda y limpia la banda inferior. La copia respeta pitch y solapamiento. Las posiciones editables también se desplazan o marcan invisibles, por lo que Backspace sigue borrando su último carácter visible. No hay buffer completo de celdas, historial, scrollback ni shell.

La API `terminal_write_system[_line]()` antepone `<Autarsys> `; `terminal_begin_input()` antepone `<User> `; `terminal_write_console[_line]()` antepone `<> `. Los saltos LF de salida comienzan una línea lógica nueva con el marcador apropiado, mientras que los wraps no lo repiten. Los marcadores no pertenecen al búfer editable y la salida marcada conserva su longitud.

El submit copia la entrada Unicode en contexto normal y avanza la línea sin mostrar prompt. Shift+Enter guarda un LF en el mismo búfer y avanza visualmente; Enter entrega el bloque al intérprete. `command_interpreter_process()` divide el bloque por LF y despacha cada línea en orden, ignorando entradas vacías. Los errores desconocido y de parámetros se informan en su posición y no impiden continuar. Una cancelación cooperativa detiene el bloque. Tras completar el procesamiento se crea una sola entrada nueva. `builtin_commands_init()` registra la tabla de comandos; fallos vacían el registro y abortan el arranque mediante diagnóstico COM1. `test` recorre el charset interno; `say` envía spans Unicode; `clear` usa la terminal; `color` usa la paleta lógica salvo negro; `info` y el banner de arranque comparten líneas; `help` enumera las definiciones reales del registro; `command` ofrece una respuesta fija y `char` consulta el nombre interno del charset. Ver [COMMANDS.md](COMMANDS.md) para el contrato y el procedimiento de extensión.

`reboot` llama a `system_reboot()` en `kernel/arch/x86_64/reboot.c`, que solicita el reset mediante i8042 y usa un triple fault como respaldo. El acceso a puertos y la operación no retornable quedan fuera del manejador del comando.

La distribución de códigos, conversión y detalles de dibujo están en [CHARSET_AND_RENDERING.md](CHARSET_AND_RENDERING.md).
