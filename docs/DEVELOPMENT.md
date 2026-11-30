# Flujo de desarrollo

1. Revisa `git status` y el código de la capa antes de editar.
2. Consulta `PROJECT.md`, `ARCHITECTURE.md`, `DECISIONS.md` y `ROADMAP.md`; para almacenamiento o seguridad, consulta también sus documentos dedicados.
3. Haz cambios pequeños y por capa. No introduzcas dependencia del kernel Linux ni accesos de hardware desde la shell.
4. El Makefile define `make kernel`, `make iso`, `make run`, `make run-uefi`, `make check-tools`, `make clean` y `make help`. Consulta `ENVIRONMENT.md` para dependencias y límites actuales.
5. No hay suite ni objetivo automatizado de pruebas. Si compilas o ejecutas QEMU, indica exactamente el comando y resultado; no infieras éxito.
6. Usa imágenes QEMU para futuras pruebas de escritura. No pruebes sobre discos físicos.
7. Preserva los cambios del usuario. No hagas commits ni pushes sin autorización explícita.

## Entrada e interrupciones x86-64

El código de puertos común está en `include/autarsys/io.h` y `kernel/arch/x86_64/io.c`; no dupliques `inb/outb` en drivers. La IDT y el PIC viven en `kernel/arch/x86_64/`, la entrada de IRQ está en `interrupts.S`, el controlador i8042 en `kernel/drivers/ps2.c` y la cola de bytes en `kernel/input/keyboard.c`. La IRQ1 debe seguir breve: leer el byte, publicarlo o contabilizar desbordamiento y enviar un único EOI; no imprimir ni dibujar desde ella. Lee también `ARCHITECTURE.md` y `ROADMAP.md` antes de extender este subsistema.

El kernel hereda de Limine la GDT y usa el CS actual como selector de las puertas; todavía no instala GDT propia. Los vectores no manejados terminan en una parada segura. En el bucle con `hlt`, conserva el patrón `cli`, comprobar/consumir, luego `sti; hlt` para cerrar la carrera entre comprobar la cola y dormir.

## Teclado y mapas

La cola SPSC tiene un único consumidor normal: `keyboard_try_get_event()`, que el bucle principal despacha a `terminal_input_character()`, `terminal_input_backspace()` o `terminal_input_submit()`. No mezcles llamadas concurrentes a `keyboard_try_pop_scancode()` con esa API. Set 1 se convierte primero a `autarsys_keycode_t` en `scancode_set1.c`; `keyboard.c` mantiene modificadores; `keymap.c` genera puntos Unicode o acciones. El mapa se selecciona en `include/autarsys/config.h` (`AUTARSYS_KEYBOARD_LAYOUT_DEFAULT`, ES por defecto). La terminal usa la conversión compartida del charset y conserva su línea editable en puntos Unicode; no conviertas los caracteres a glifos dentro del driver ni dibujes desde una IRQ.

## Intérprete de comandos

La terminal confirma líneas con `terminal_input_submit()` y las entrega como puntos Unicode más una longitud, sin abrir el prompt siguiente. El bucle llama a `command_interpreter_process()` y luego a `terminal_begin_input()`. El parser está en `kernel/command/parser.c`, el registro fijo en `registry.c`, despacho en `interpreter.c` y built-ins en `kernel/command/builtin/`; consulta `docs/COMMANDS.md` antes de extenderlos. Para añadir un comando, crea un manejador, añade metadatos y comprueba el resultado de `command_registry_register()` en `builtin.c`. Valida argumentos antes de mostrar salida, usa APIs de terminal y devuelve `AUTARSYS_COMMAND_INVALID_PARAMETER` para el error común. No mantengas otra lista para `help`: recorre `command_registry_count/get`.

## Registro de validación documental

La auditoría que estableció esta documentación leyó el Makefile, el linker, la configuración Limine, fuentes, cabeceras y documentación. No ejecutó compilaciones, tests ni QEMU. El estado de implementación se basa en la presencia del código fuente, no en validación de runtime.
