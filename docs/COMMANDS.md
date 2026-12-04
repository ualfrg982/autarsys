# Intérprete y registro de comandos

Para implementar un comando nuevo, sigue la [guía de desarrollo de comandos](COMMAND_DEVELOPMENT.md); este documento mantiene la sintaxis y el comportamiento de los comandos disponibles.

## Estado

El parser, el registro estático, el despacho genérico y los once comandos integrados están **IMPLEMENTADOS**. `builtin_commands_init()` registra `test`, `say`, `clear`, `color`, `info`, `help`, `command`, `char`, `reboot`, `record` y `play`, en ese orden. Si un registro falla, la inicialización lo vacía y el arranque informa del error por COM1. El texto desconocido produce `<> Not a command.`; parámetros inválidos producen `<> Invalid parameter.`.

## Entrega de entrada

`terminal_input_submit(destination, capacity, length)` copia los puntos Unicode de la entrada confirmada, incluidos los LF introducidos con Shift+Enter, comunica su longitud y cierra la edición sin borrar el texto ni dibujar otro marcador. Si el destino no cabe, falla y mantiene la entrada editable. El bucle pasa esa copia a `command_interpreter_process()`, que separa y ejecuta secuencialmente cada línea. Al terminar todo el bloque, llama una sola vez a `terminal_begin_input()`; así las respuestas aparecen antes del siguiente `<User> `.

Shift+Enter añade un separador LF al búfer y avanza a otra fila lógica sin someter ni borrar lo escrito. Enter confirma el bloque completo. El primer LF puede estar al inicio; las líneas vacías (incluidas las formadas solo por espacios/tabs) se ignoran. Los comandos no vacíos se procesan en orden; un comando desconocido o con parámetros inválidos imprime su error y la secuencia continúa. Una cancelación con Escape detiene el bloque en el comando interrumpido. El límite total sigue siendo `AUTARSYS_TERMINAL_INPUT_CAPACITY` (256 puntos por defecto, contando los LF).

## Análisis

`command_parse_line()` recibe un array `uint32_t` de una sola línea y su longitud. El intérprete retira primero los LF delimitadores, por lo que el parser no mezcla líneas. Omite espacios ASCII y tabuladores al principio/final, separa palabras por esos mismos dos caracteres y no crea tokens vacíos. El nombre es el primer token; los siguientes forman los argumentos. La coincidencia distingue mayúsculas/minúsculas y no convierte Unicode a ASCII. Un nombre no ASCII no coincide con los identificadores registrados.

Cada token es `autarsys_text_span_t` (`data`, `length`) y referencia la línea original. `argument_text` contiene desde el primer argumento al último, preservando espacios y tabuladores internos y todos los puntos Unicode; no presupone NUL final. No se interpretan comillas, escapes, tuberías ni redirecciones.

## Registro

`autarsys_command_definition_t` reúne nombre, sintaxis, descripción, mínimo/máximo de argumentos y manejador. `command_registry_register()` copia la definición a una tabla fija de capacidad `AUTARSYS_COMMAND_REGISTRY_CAPACITY` (32 por defecto); las cadenas deben tener duración estática. Se rechazan metadatos incompletos, nombres inválidos, duplicados y desbordamiento de capacidad. El nombre debe comenzar con `a-z` y continuar con `a-z`, `0-9`, `_` o `-`.

`command_registry_count()`, `command_registry_get()`, `command_registry_find()` y `command_registry_contains()` permiten consultar el registro, también para que `help` recorra las definiciones. No se reserva memoria dinámicamente. Los manejadores devuelven éxito o `AUTARSYS_COMMAND_INVALID_PARAMETER`; el intérprete centraliza los mensajes de error.

Cada manejador recibe `autarsys_command_context_t`, que contiene la invocación y callbacks para cancelación y control de grabación/reproducción. Debe consultar `command_context_should_cancel()` antes de efectos difíciles de revertir y periódicamente durante trabajo largo, devolviendo `AUTARSYS_COMMAND_INTERRUPTED` si se solicita parar. El intérprete muestra exactamente `<> Process interrupted.`. Escape solicita la cancelación; mientras corre un comando, caracteres, Enter y Backspace se consumen y descartan, y después se drena cualquier evento pendiente antes del siguiente `<User> `. `record` y `play` usan `command_context_request_recording()` y `command_context_request_playback()`; no procesan teclado ni invocan el intérprete desde el manejador. Los comandos actuales no solicitan entrada interactiva; para añadirla en el futuro hará falta una política explícita de distribución de eventos. Escape queda reservado como cancelación general.

## Comandos integrados

| Comando | Sintaxis | Comportamiento |
|---|---|---|
| `test` | `test` | Imprime en orden los 120 glifos de los códigos internos 8–127, en 15 filas de ocho. Omite completamente la fila de controles 0–7, incluido SPACE (índice 2). |
| `say` | `say [text]` | Emite el tramo original de argumentos en una línea, preservando puntos Unicode y espacios internos. Acepta hasta `AUTARSYS_COMMAND_MAX_ARGUMENTS` tokens, limitado además por la línea de 256 puntos. |
| `clear` | `clear` | Limpia el framebuffer y reinicia el cursor; conserva el primer plano. El bucle muestra después un único `<User> `. |
| `color` | `color [color]` | Cambia el primer plano para lo que se dibuje a continuación. Nombres: `white`, `red`, `green`, `blue`, `yellow`, `magenta`, `cyan`. `black` queda reservado al fondo. |
| `info` | `info` | Emite el mismo banner compartido con el marcador `<>`. |
| `help` | `help` | Recorre el registro y presenta sintaxis/descripción, incluido él mismo. Los comandos nuevos aparecen al registrarse correctamente. |
| `command` | `command` | Muestra `Which one?`. |
| `char` | `char [character]` | Muestra el identificador interno del carácter Unicode indicado, por ejemplo `AUTARSYS_CHAR_N_TILDE`. Acepta un punto de código soportado como único argumento. |
| `reboot` | `reboot` | Muestra `Restarting system.` y reinicia el equipo. No vuelve al prompt. |
| `record` | `record` | Imprime `Recording...` y guarda en memoria la siguiente entrada no vacía confirmada, incluidas sus líneas separadas con Shift+Enter. El bloque se ejecuta normalmente al guardarse; una entrada nueva reemplaza la grabación anterior. |
| `play` | `play` | Ejecuta secuencialmente el último bloque guardado. Repite órdenes, no sus resultados previos. Si no hay grabación, imprime `No command recorded.`. Un `play` dentro de una reproducción no inicia recursión. |

La tabla de `test` contiene exactamente los 120 códigos 8–127 del charset, agrupados en quince filas de ocho. No imprime SPACE ni ningún otro código 0–7. La lista se obtiene directamente de los códigos Autarsys, no de ASCII/Unicode.

Para añadir un comando, implementa su manejador bajo `kernel/command/builtin/`, declara el nombre/sintaxis/descripción y límites en `builtin.c`, y comprueba el resultado de registro. El manejador valida primero los parámetros semánticos y solo entonces produce salida con la API de terminal; devuelve `AUTARSYS_COMMAND_INVALID_PARAMETER` para que el intérprete emita el error común. No añadas entradas a una lista propia de `help`.

`info` y el arranque comparten los datos de `kernel/console/system_banner.c`; solo cambia el origen del marcador. No se imprimen en `info` los mensajes internos de diagnóstico COM1.

`reboot` llama a `system_reboot()` desde la capa de arquitectura: intenta el reset de CPU del i8042 y provoca un triple fault si el controlador no reinicia el equipo. El manejador no retorna, por lo que el bucle no abre otro prompt.

`record` usa una solicitud del contexto de comando para armar una captura de un solo uso. El intérprete copia el siguiente bloque de puntos Unicode no vacío (máximo 256, con LF incluidos) antes de ejecutarlo; las líneas vacías no consumen la captura. Puede guardarse texto que luego resulte ser un comando desconocido o inválido. `play` solicita al intérprete volver a despachar la copia almacenada dentro del mismo procesamiento, sin generar otro prompt ni guardar la salida resultante. La grabación es volátil y se pierde al reiniciar. Si un comando almacenado es `play`, esa llamada se ignora durante la reproducción para evitar recursión.
