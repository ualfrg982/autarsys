# Hoja de ruta

Los estados describen el código y las validaciones registradas. **IMPLEMENTADO** indica que existe código fuente; la validación de build o ejecución solo se considera realizada cuando se documenta explícitamente en la fase y en [DEVELOPMENT_LOG.md](DEVELOPMENT_LOG.md).

## 0.1 — Arranque y consola (**IMPLEMENTADO Y VALIDADO EN QEMU**)

Limine base revision 3, kernel C freestanding, framebuffer RGB32, salida COM1, fuente Autarsys Mono 5×7 con charset interno de 7 bits, conversión UTF-8, paleta lógica fija de ocho colores y renderizado 2×. La paleta y escala se validan en el registro de desarrollo. El prompt aún no acepta texto; el teclado produce eventos en el bucle del kernel y su integración con terminal queda en 0.2.

## 0.2 — CPU, teclado y shell (**IMPLEMENTADO PARCIALMENTE**)

**IMPLEMENTADO:** IDT con entradas seguras para todos los vectores, PIC 8259 remapeado, IRQ1 PS/2 y cola SPSC de 128 bytes; decodificador Set 1 con Make/Break, E0, Pause y Print Screen; estado Shift/Caps/Ctrl/Alt; mapas ES y US; eventos Unicode y su integración con la terminal. La terminal dibuja caracteres, Enter y Backspace mediante una línea editable fija de 256 puntos de código y conserva prompt/contenido previo al borrar. **PENDIENTE:** GDT propia, gestión de excepciones, temporizador, scroll, historial y shell (`help`, `clear`, `echo`, `version`).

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

Elegir hardware de almacenamiento real y prioridades para USB, audio, brillo, volumen, beep, música, apagado/reinicio y restauración. Son objetivos, no funciones implementadas.
