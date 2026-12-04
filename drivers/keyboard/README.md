# Teclado PS/2 y mapas

## Estado actual

El kernel recibe Set 1 mediante IRQ1 del i8042 y consume los bytes en contexto normal. `scancode_set1.c` produce identificadores físicos; `keyboard.c` mantiene modificadores y entrega eventos Unicode, Enter, Backspace o Escape. Los mapas están en `kernel/input/keymap.c`; ES es el predeterminado (`include/autarsys/config.h`) y US está disponible.

Alt izquierdo y AltGr derecho (`E0 38`) conservan estados internos distintos, pero ambos seleccionan el mismo nivel alternativo del mapa; con Shift seleccionan el cuarto nivel. Ctrl izquierdo y derecho se agregan en un estado lógico común y suprimen escritura. Shift izquierdo y derecho también son equivalentes. Shift+Enter emite un evento de salto visual de línea y no confirma ni ejecuta el comando; Enter sin Shift sí confirma la línea. Shift y Caps Lock se combinan con XOR para las letras.

## Mapas y teclas muertas

En ES se conservan los signos existentes y se completan, entre otros, Alt+1 `|`, Alt+2 `@`, Alt+3 `#`, Alt+4 emite U+263B, Alt+5 `€` / Shift+Alt+5 `¢`, Alt+6 `¬`, Alt+7 `×`, Alt+8 `▒` (glifo checkerboard), Alt+9 `█`, Alt+0 `□`, Alt+posición de corchete izquierda `[` / Shift+Alt `{`, Alt+posición de corchete derecha `]` / Shift+Alt `}`, Alt+posición `º` `\\` y Alt+tecla `¡` (vacío). Shift+3 emite U+2665; ambos valores heredados se conservan como alias de charset para mostrar ahora `MIDDLE_DOT` y `TILDE`, respectivamente. `º` produce `°` y con Shift `^`. La tecla física `´` produce acento muerto con base y diéresis muerta con Shift, y `{` con Alt. La antigua posición de tecla muerta de corchete queda vacía con base y produce `^` con Shift. La tecla `ç` produce `}` con Alt y conserva `|` con Shift+Alt. La tecla ISO adicional Set 1 `0x56` produce `<` y `>` con Shift. `ñ/Ñ` y `ç/Ç` conservan sus posiciones ES.

En US se conservan los niveles base/Shift. Alt compartido añade `ñ/Ñ` en N, `ç/Ç` en C, `€` en E, `¢` en Shift+Alt+5, `¬` en Alt+6, `°` en Alt+O y `×` en Alt+X. La tecla grave junto al 1 actúa como tecla muerta: normal para agudo y Shift para diéresis.

En ES la posición física `KEY_APOSTROPHE_POSITION` (tecla rotulada `´/¨`) produce tecla muerta con normal y diéresis con Shift. Solo se componen `a/e/i/o/u` y sus mayúsculas con agudo, y `u/U` con diéresis. Un símbolo, consonante, espacio o tecla sin asignación en el nivel activo cancela la composición; la tecla imprimible se procesa normalmente si corresponde. Backspace, Enter y Escape también cancelan la composición; Escape produce un evento, nunca un carácter.

Los glifos gráficos de contorno, barra vertical, bloque y tablero admiten los alias Unicode U+25A1, U+2502, U+2588 y U+2592, respectivamente. Los dos últimos códigos internos son ahora `MIDDLE_DOT` y `TILDE`; U+2665/U+263B se mantienen como alias de compatibilidad para las asignaciones ES existentes de Shift+3 y Alt+4, por lo que dibujan esos nuevos glifos en vez de corazón/sonrisa. `char [character]` informa del nombre simbólico interno. `~` se admite como ASCII. `charset.c` es la autoridad para saber si un punto Unicode se puede dibujar.

## Cancelación de comandos

Durante un manejador sincrónico, IRQ1 solo llena la cola existente. El intérprete entrega al comando un contexto con `command_context_should_cancel()`. La consulta drena eventos ordinarios y recuerda Escape; los comandos largos consultan en puntos seguros. El intérprete emite `<> Process interrupted.` y el bucle abre un prompt nuevo. Mientras corre un comando se descartan caracteres, Enter y Backspace, para que no se filtren a la entrada siguiente. No hay todavía comandos interactivos que reciban el teclado.

La cancelación es cooperativa: una operación breve o un manejador que no consulte el contexto puede finalizar antes de reaccionar. No se ejecuta lógica de comandos en IRQ1 ni se interrumpe el flujo de C desde una interrupción.
