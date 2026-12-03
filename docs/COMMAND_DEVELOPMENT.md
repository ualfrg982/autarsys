# Guía para implementar comandos

Esta guía describe el contrato actual del intérprete. Al cambiar el parser, el registro, el contexto de ejecución, la cancelación o la salida de comandos, actualiza esta guía y `COMMANDS.md` en el mismo cambio.

## Capas y flujo

La terminal entrega al intérprete la entrada confirmada como puntos Unicode (`uint32_t`) más longitud. Shift+Enter conserva un LF dentro del mismo búfer editable y permite componer varias líneas; Enter confirma el bloque entero. El intérprete procesa cada segmento entre LF en orden, ignorando los vacíos, mediante `command_parse_line()`, que crea vistas (`autarsys_text_span_t`) sin copiar ni terminar los tokens con NUL. Los errores de comando desconocido y parámetros inválidos no detienen las líneas siguientes. Escape cancela cooperativamente el comando activo y detiene el resto del bloque. Después de procesar se abre un solo prompt nuevo.

El parser separa por espacio ASCII y tabulador, ignora los separadores iniciales/finales y no implementa comillas, escapes, tuberías ni redirecciones. Conserva Unicode en argumentos. `invocation->argument_text` conserva el tramo original entre el primer y último argumento, incluidos los espacios internos; úsalo para comandos como `say` que repiten texto. Las vistas solo son válidas durante la llamada al manejador: no guardes sus punteros.

## Añadir un comando integrado

1. Crea `kernel/command/builtin/<nombre>.c` e implementa un manejador con firma `autarsys_command_result_t builtin_<nombre>(const autarsys_command_context_t *context)`.
2. Decláralo en `kernel/command/builtin/builtin_internal.h`.
3. Añade su definición a la tabla de `kernel/command/builtin/builtin.c`, con nombre, sintaxis, descripción, mínimo/máximo de argumentos y manejador.
4. Añade el archivo a `SOURCES` en `Makefile`.
5. Actualiza la tabla de comandos de `COMMANDS.md` y esta guía si cambió el contrato o el patrón de extensión.

Ejemplo mínimo:

```c
#include <autarsys/command.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_example(
    const autarsys_command_context_t *context) {
    if (context->invocation->argument_count != 0)
        return AUTARSYS_COMMAND_INVALID_PARAMETER;
    if (command_context_should_cancel(context))
        return AUTARSYS_COMMAND_INTERRUPTED;
    terminal_write_console_line("Example response.");
    return AUTARSYS_COMMAND_OK;
}
```

Los nombres registrados deben empezar por `a-z`; después pueden contener `a-z`, `0-9`, `_` o `-`. Usa metadatos de duración estática. El registro es fijo (`AUTARSYS_COMMAND_REGISTRY_CAPACITY`, 32 por defecto), rechaza duplicados y exige que el mínimo no supere el máximo. El máximo no puede exceder `AUTARSYS_COMMAND_MAX_ARGUMENTS` (128). `builtin_commands_init()` registra los comandos en el orden que muestra `help` y revierte el registro completo si falla una definición.

## Argumentos, validación y salida

El intérprete valida automáticamente la cantidad de argumentos declarada. Cada manejador debe validar también el contenido semántico antes de producir salida o cambiar estado. Devuelve `AUTARSYS_COMMAND_INVALID_PARAMETER` para que el intérprete muestre `<> Invalid parameter.`. No imprimas ese error desde el manejador. Los nombres desconocidos producen `<> Not a command.` y las líneas vacías no generan error.

Para salida usa `terminal_write_console()`, `terminal_write_console_line()`, `terminal_write_console_codepoints_line()` o `terminal_write_console_codes_line()`, según el tipo de datos. La terminal administra `<> `, saltos lógicos, color, wrap y scroll. No añadas el marcador manualmente. Para `clear`, no escribas una respuesta que vaya a borrarse; el flujo abre el prompt cuando termina el intérprete. `help` debe consultar `command_registry_count()` y `command_registry_get()`, no mantener otra lista. Comparte las fuentes de datos de información del sistema en vez de duplicar el banner.

## Cancelación y entrada

Los manejadores reciben `autarsys_command_context_t`. Consulta `command_context_should_cancel(context)` antes de efectos y periódicamente durante trabajo largo. Si se solicita parar, termina en un punto seguro y devuelve `AUTARSYS_COMMAND_INTERRUPTED`; el intérprete imprime `<> Process interrupted.`. El contexto también ofrece `command_context_request_recording()` y `command_context_request_playback()` para solicitar al intérprete que capture la siguiente entrada o reproduzca la secuencia guardada; los manejadores no copian bloques ni llaman al intérprete recursivamente. No bloquees esperando teclado ni llames al decodificador desde el comando: mientras corre un comando, la entrada normal se descarta y Escape se reserva para cancelarlo. Un futuro comando interactivo requiere diseñar primero una política explícita de propiedad y entrega de eventos.

Un comando de terminación del sistema, como `reboot`, puede ser deliberadamente no retornable. Declara esa operación en una interfaz propia de sistema/arquitectura; el manejador debe validar parámetros, consultar cancelación antes del efecto irreversible y no asumir que el intérprete podrá mostrar otro prompt.

## Registro de cambios y verificación

Mantén `COMMANDS.md` alineado con los comandos registrados, sintaxis, argumentos y efectos observables. `record`/`play` requieren describir dónde se guarda la entrada (no la salida), límites y política ante secuencias anidadas. Si cambia el parser, los spans, las reglas de separación, el registro, el resultado del manejador, el contexto/cancelación o el orden de apertura del siguiente prompt, actualiza esta guía, `COMMANDS.md` y la documentación de arquitectura/desarrollo afectada.

El repositorio no tiene un objetivo de tests automatizados. Comprueba los comandos nuevos con el procedimiento disponible en `docs/DEVELOPMENT.md` y comunica únicamente compilaciones, harnesses o ejecuciones QEMU que realmente hayas realizado.
