# Hoja de ruta

Los estados describen el código y las validaciones registradas. **IMPLEMENTADO** indica que existe código fuente; la validación de build o ejecución solo se considera realizada cuando se documenta explícitamente en la fase y en [DEVELOPMENT_LOG.md](DEVELOPMENT_LOG.md).

## 0.1 — Arranque y consola (**IMPLEMENTADO Y VALIDADO EN QEMU**)

Limine base revision 3, kernel C freestanding, framebuffer RGB32, salida COM1, fuente Autarsys Mono 5×8 con charset interno de 7 bits, conversión UTF-8, paleta lógica fija de ocho colores, renderizado 2× y consola gráfica. La resolución solicitada es provisionalmente 1200×720×32 (100×40 celdas). La terminal interactiva y su consolidación (marcadores, wrap y scroll) se encuentran en 0.2.

## 0.2 — CPU, teclado y shell (**IMPLEMENTADO PARCIALMENTE**)

**IMPLEMENTADO:** IDT, PIC, IRQ1/PS2, decodificador Set 1, mapas ES/US con Alt/AltGr compartidos y estados separados, composición limitada de teclas muertas, evento Escape y terminal con edición fija de 256 puntos, marcadores, wrap y scroll. Shift+Enter separa comandos dentro del búfer editable; Enter confirma el bloque y el intérprete ejecuta cada línea en orden, omite líneas vacías y continúa tras errores no fatales. `record` guarda el siguiente bloque no vacío de órdenes en memoria y `play` lo vuelve a ejecutar; no se guardan resultados y una nueva captura sobrescribe la anterior. Los comandos registrados pueden detenerse cooperativamente con Escape y descartan entrada ordinaria durante su ejecución. El intérprete analiza spans Unicode, registra comandos estáticos, valida argumentos y centraliza errores. Subfase C añade `test`, `say`, `clear`, `color`, `info`, `help`; `command`, `char`, `reboot`, `record` y `play` amplían el registro. `reboot` reinicia mediante i8042 con respaldo x86-64 por triple fault. **PENDIENTE:** apagado, comandos interactivos, GDT propia, gestión de excepciones, temporizador, historial, scrollback y shell completa.

## 0.3 — Memoria (**PLANIFICADO**)

Mapa de memoria Limine, asignación física/virtual y heap.

## 0.4 — Bloques y pruebas en QEMU (**PROPUESTO**)

Imagen virtual, lectura/escritura/flush y pruebas. VirtIO-blk aparece como candidato en notas de drivers; interfaz y elección del dispositivo aún deben concretarse.

## 0.5–0.7 — AFS, VFS y archivos (**PLANIFICADO**)

Leer AFS, luego escritura y recuperación; después VFS, home, directorios, editor, búsquedas y `tree`. El formato y sus mecanismos de recuperación siguen siendo diseño preliminar.

## 0.8 — Instalación y modo Live (**PROPUESTO**)

GPT con ESP FAT32 y volumen AFS; primero imagen AFS en RAM. La persistencia Live requiere USB host, Mass Storage y bloques.

## 0.9 — Cifrado y autenticación (**PLANIFICADO**)

Tras estabilizar almacenamiento, evaluar biblioteca, KDF, aleatoriedad, cifrado autenticado y recuperación. El cifrado no existe actualmente.

## 1.0 — Hardware y funciones de plataforma (**PENDIENTE DE DECISIÓN**)

Elegir hardware de almacenamiento real y prioridades para USB, audio, brillo, volumen, beep, música, apagado y restauración. El reinicio básico ya está implementado mediante `reboot`; el apagado ordenado sigue pendiente.
