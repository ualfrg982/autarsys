# Autarsys: propósito y alcance

## Propósito

Autarsys es un sistema operativo educativo creado desde cero. No es una distribución Linux ni pretende ejecutar programas de otros sistemas. Su objetivo es un sistema cerrado, sencillo, de un único usuario, manejado mediante una CLI propia.

## Requisitos y restricciones

- **PLANIFICADO:** x86-64, firmware UEFI y Limine; kernel monolítico, inicialmente sin multitarea, escrito principalmente en C con ensamblador cuando sea necesario.
- **DECIDIDO:** un usuario principal, sin permisos de archivos POSIX; sin GUI, red, Bluetooth, Wi-Fi ni compatibilidad general con sistemas de archivos externos.
- **DECIDIDO:** Autarsys accederá a su almacenamiento dedicado. FAT32 se limita a la partición EFI para el arranque.
- **PLANIFICADO:** formato propio AutarsysFS (AFS), con cifrado como capa independiente. Un formato propietario no cifra datos.
- **PLANIFICADO:** Live inicial con imagen cargada a RAM; persistencia en USB requiere controladores host, almacenamiento masivo y capa de bloques.
- Se permiten bibliotecas especializadas justificadas y adaptadas al entorno freestanding; Autarsys no dependerá del kernel Linux.

## Funcionalidades objetivo

**PLANIFICADO:** terminal, teclado y pantalla; directorios y `home`; crear, editar, eliminar, buscar y recorrer archivos (`tree`); apagado; logo de arranque; beep; brillo y volumen; reproducción musical; configuración del nombre de usuario y contraseña; restauración de datos; colores e información del equipo. **IMPLEMENTADO:** reinicio básico mediante el comando `reboot`.

**IMPLEMENTADO PARCIALMENTE:** terminal gráfica interactiva conectada al teclado PS/2 mediante mapas ES/US, con entrada editable de 256 puntos Unicode, marcadores, scroll y parser. Shift+Enter añade un salto lógico al bloque editable; Enter confirma y ejecuta sus comandos línea por línea, omitiendo vacías y continuando tras errores de comando/parámetros. `record` guarda en memoria el siguiente bloque de órdenes no vacío y `play` lo ejecuta de nuevo; se almacenan las órdenes y no su salida. Alt y AltGr mantienen estados distintos y comparten el mapa alternativo; hay teclas muertas acotadas y evento Escape. Los comandos pueden cancelarse cooperativamente; durante su ejecución se descarta la entrada ordinaria. Están implementados `test`, `say`, `clear`, `color`, `info`, `help`, `command`, `char`, `reboot`, `record` y `play` sobre un registro centralizado. No hay shell completa, comandos interactivos, historial ni scrollback.

## Estado actual

El código fuente implementa la entrada del kernel, framebuffer RGB32, Autarsys Mono 5×8, charset UTF-8, paleta de 8 colores, renderizado 2×, terminal editable con marcadores y scroll, teclado PS/2 con mapas ES/US, intérprete/registro y once comandos integrados. La resolución 1200×720 es provisional. AFS, VFS, shell completa, gestión de memoria y almacenamiento siguen pendientes.

Consulta [ARCHITECTURE.md](ARCHITECTURE.md), [DECISIONS.md](DECISIONS.md) y [ROADMAP.md](ROADMAP.md) para detalles y estados.
