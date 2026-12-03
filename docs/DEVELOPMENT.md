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

La cola SPSC tiene un único consumidor normal: `keyboard_try_get_event()`. Set 1 se convierte a `autarsys_keycode_t`; `keyboard.c` mantiene por separado Shift izquierdo/derecho, Caps, Ctrl izquierdo/derecho, Alt izquierdo y AltGr derecho (`E0 38`). Ctrl y Shift se agregan como estados lógicos equivalentes; Alt y AltGr seleccionan el mismo mapa alternativo sin perder sus estados físicos distintos. `keymap.c` aplica niveles base, Shift, Alt y Shift+Alt. Shift+Enter guarda un LF en la entrada editable y avanza a una nueva línea sin confirmar; Enter sin Shift somete el bloque de entrada. El mapa se selecciona en `include/autarsys/config.h` (ES por defecto). La composición se limita al acento agudo y la diéresis documentados en `drivers/keyboard/README.md`; no se implementa Unicode genérico. Escape es evento y no carácter. No consumas la cola raw junto con la API de eventos.

## Intérprete de comandos

Shift+Enter añade un LF a la entrada editable sin someterla; Enter entrega el bloque con puntos Unicode y longitud mediante `terminal_input_submit()`. El intérprete separa por LF y ejecuta cada línea en secuencia; omite líneas vacías y continúa tras errores de comando o parámetros. Al final se abre un solo prompt con `terminal_begin_input()`. `record` arma la captura del siguiente bloque no vacío en memoria; `play` vuelve a despachar ese bloque mediante callbacks del contexto de comando. Las nuevas órdenes deben registrar ambos comandos en el registro central y actualizar [COMMANDS.md](COMMANDS.md). El parser está en `kernel/command/parser.c`, el registro fijo en `registry.c`, despacho en `interpreter.c` y built-ins en `kernel/command/builtin/`; consulta [COMMANDS.md](COMMANDS.md) y [COMMAND_DEVELOPMENT.md](COMMAND_DEVELOPMENT.md) antes de extenderlos. Cada manejador recibe `autarsys_command_context_t` y debe consultar `command_context_should_cancel()` en puntos seguros de trabajo prolongado. Devuelve `AUTARSYS_COMMAND_INTERRUPTED` al cancelar; el intérprete centraliza `Process interrupted.` y detiene el resto del bloque. Durante la ejecución se descartan eventos ordinarios para que no pasen al prompt siguiente. Las futuras órdenes interactivas necesitan una política explícita de propiedad/eventos y no deben consumir directamente la cola compartida.

## Registro de validación documental

La auditoría que estableció esta documentación leyó el Makefile, el linker, la configuración Limine, fuentes, cabeceras y documentación. No ejecutó compilaciones, tests ni QEMU. El estado de implementación se basa en la presencia del código fuente, no en validación de runtime.
