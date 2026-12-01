# Teclado PS/2 y mapas

## Estado actual

El kernel recibe Set 1 mediante IRQ1 del i8042 y consume los bytes en contexto normal. `scancode_set1.c` produce identificadores físicos; `keyboard.c` mantiene modificadores y entrega eventos Unicode, Enter, Backspace o Escape. Los mapas están en `kernel/input/keymap.c`; ES es el predeterminado (`include/autarsys/config.h`) y US está disponible.

Alt izquierdo no genera texto ni activa AltGr. Alt derecho con prefijo `E0` activa el tercer nivel; Shift+AltGr usa el cuarto. Ctrl y Alt izquierdo suprimen caracteres. Shift y Caps Lock se combinan con XOR para las letras.

## Mapas y teclas muertas

En ES se conservan los signos existentes y se completan, entre otros, AltGr+1 `|`, AltGr+2 `@`, AltGr+3 `#`, AltGr+4 `°` / Shift+AltGr+4 `×`, AltGr+5 `€` / Shift+AltGr+5 `¢`, AltGr+6 `¬`, AltGr+posición de corchete izquierda `[` / Shift+AltGr `{`, AltGr+posición de corchete derecha `]` / Shift+AltGr `}`, AltGr+posición grave `\` y AltGr+igual `^`. La tecla ISO adicional Set 1 `0x56` produce `<` y `>` con Shift. `ñ/Ñ` y `ç/Ç` conservan sus posiciones ES.

En US se conservan los niveles base/Shift. AltGr añade `ñ/Ñ` en N, `ç/Ç` en C, `€` en E, `¢` en Shift+AltGr+5, `¬` en AltGr+6, `°` en AltGr+O y `×` en AltGr+X. La tecla grave junto al 1 actúa como tecla muerta: normal para agudo y Shift para diéresis.

En ES la posición física que corresponde al acento agudo produce tecla muerta con normal y diéresis con Shift. Solo se componen `a/e/i/o/u` y sus mayúsculas con agudo, y `u/U` con diéresis. Un símbolo, consonante o espacio siguiente cancela la composición y se procesa normalmente. Backspace, Enter y Escape también la cancelan; Escape produce un evento, nunca un carácter.

El charset incluye caracteres adicionales que siguen sin atajo, como algunos glifos gráficos, corazón y sonrisa. No se asignan deliberadamente. `~` tampoco existe en la fuente. `charset.c` es la autoridad para saber si un punto Unicode se puede dibujar.

## Cancelación de comandos

Durante un manejador sincrónico, IRQ1 solo llena la cola existente. El intérprete entrega al comando un contexto con `command_context_should_cancel()`. La consulta drena eventos ordinarios y recuerda Escape; los comandos largos consultan en puntos seguros. El intérprete emite `<> Process interrupted.` y el bucle abre un prompt nuevo. Mientras corre un comando se descartan caracteres, Enter y Backspace, para que no se filtren a la entrada siguiente. No hay todavía comandos interactivos que reciban el teclado.

La cancelación es cooperativa: una operación breve o un manejador que no consulte el contexto puede finalizar antes de reaccionar. No se ejecuta lógica de comandos en IRQ1 ni se interrumpe el flujo de C desde una interrupción.
