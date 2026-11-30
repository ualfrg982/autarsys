# Intérprete y registro de comandos

## Estado

El parser, el registro estático y el despacho genérico están **IMPLEMENTADOS**. El registro del kernel se inicializa vacío. No hay comandos integrados: cualquier nombre no vacío produce `<> Not a command.`. Si el número de argumentos no coincide con los límites de una definición, o el manejador devuelve rechazo, se muestra `<> Invalid parameter.`. Los comandos `test`, `say`, `clear`, `color`, `info` y `help` siguen pendientes.

## Entrega de entrada

`terminal_input_submit(destination, capacity, length)` copia los puntos Unicode de la línea confirmada, comunica su longitud y cierra la edición sin borrar el texto ni dibujar otro marcador. Si el destino no cabe, falla y mantiene la línea editable. El bucle normal pasa esa copia a `command_interpreter_process()`. Cuando el procesamiento termina, llama una sola vez a `terminal_begin_input()`; así cualquier respuesta aparece antes del siguiente `<User> `.

Una línea vacía o formada solo por espacios/tabs no produce salida y solo prepara la siguiente entrada. El límite de entrada sigue siendo `AUTARSYS_TERMINAL_INPUT_CAPACITY` (256 puntos por defecto).

## Análisis

`command_parse_line()` recibe un array `uint32_t` y su longitud. Omite espacios ASCII y tabuladores al principio/final, separa palabras por esos mismos dos caracteres y no crea tokens vacíos. El nombre es el primer token; los siguientes forman los argumentos. La coincidencia distingue mayúsculas/minúsculas y no convierte Unicode a ASCII. Un nombre no ASCII no coincide con los identificadores registrados.

Cada token es `autarsys_text_span_t` (`data`, `length`) y referencia la línea original. `argument_text` contiene desde el primer argumento al último, preservando espacios y tabuladores internos y todos los puntos Unicode; no presupone NUL final. No se interpretan comillas, escapes, tuberías ni redirecciones.

## Registro

`autarsys_command_definition_t` reúne nombre, sintaxis, descripción, mínimo/máximo de argumentos y manejador. `command_registry_register()` copia la definición a una tabla fija de capacidad `AUTARSYS_COMMAND_REGISTRY_CAPACITY` (32 por defecto); las cadenas deben tener duración estática. Se rechazan metadatos incompletos, nombres inválidos, duplicados y desbordamiento de capacidad. El nombre debe comenzar con `a-z` y continuar con `a-z`, `0-9`, `_` o `-`.

`command_registry_count()`, `command_registry_get()`, `command_registry_find()` y `command_registry_contains()` permiten consultar el registro, también para que un futuro `help` recorra las definiciones. No se reserva memoria dinámicamente. Los manejadores devuelven éxito o `AUTARSYS_COMMAND_INVALID_PARAMETER`; el intérprete centraliza los mensajes de error. Ningún manejador está registrado por ahora.
