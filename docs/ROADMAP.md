# Hoja de ruta

Los estados describen el código inspeccionado, no una promesa de validación de compilación o ejecución. **IMPLEMENTADO** significa que existe código fuente para la capacidad indicada; no afirma que se haya probado en esta auditoría.

## 0.1 — Arranque y consola (**IMPLEMENTADO**)

Limine base revision 3, kernel C freestanding, terminal de escritura en framebuffer, fuente 5x7 y diagnóstico COM1. No hay entrada de usuario; el prompt es decorativo.

## 0.2 — CPU, teclado y shell (**PLANIFICADO**)

GDT/IDT, excepciones, interrupciones y temporizador; teclado, buffer editable y shell mínima (`help`, `clear`, `echo`, `version`). Ninguna de estas capacidades está implementada.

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
