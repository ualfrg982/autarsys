# Hoja de ruta de Autarsys

## 0.1 — Arranque y consola gráfica (incluido)
Limine, kernel x86-64, framebuffer, fuente bitmap, terminal estática y salida serie.

## 0.2 — Base de CPU y teclado
GDT/IDT, excepciones, interrupciones, controlador de temporizador, entrada de teclado en QEMU y buffer de línea. Construir la primera shell interactiva (`help`, `clear`, `echo`, `version`).

## 0.3 — Gestión de memoria
Mapa de memoria de Limine, allocator físico, memoria virtual, heap y pruebas de asignación.

## 0.4 — Capa de bloques virtual
Imagen de disco QEMU, lectura/escritura de bloques, flush y pruebas de errores. Todavía sin tocar discos físicos.

## 0.5 — AFS de solo lectura
Superblocks, bitmap, nodos y directorios; listar y leer archivos desde una imagen de prueba.

## 0.6 — AFS de escritura
Crear, renombrar, editar y borrar archivos/directorios; comprobación de consistencia y recuperación tras apagados abruptos.

## 0.7 — VFS, comandos y editor
VFS propio, `/home/<usuario>`, `ls`, `cd`, `pwd`, `mkdir`, `rmdir`, `touch`, `cat`, `edit`, `rm`, `find` y `tree`.

## 0.8 — Instalación y Live inicial
Diseño GPT: ESP FAT32 + volumen AFS. Para Live temprano, cargar imagen AFS como módulo a RAM; inicialmente no persistente.

## 0.9 — Cifrado y autenticación
Integrar biblioteca criptográfica, KDF de contraseña, cifrado autenticado, generador aleatorio y flujo de recuperación. Solo después de estabilizar AFS.

## 1.0 — Hardware seleccionado
Controlador de almacenamiento del SSD elegido (NVMe o AHCI), USB xHCI + Mass Storage para USB persistente, apagado/reinicio y pruebas sobre el portátil. Añadir después audio y control de brillo si el hardware lo permite.
