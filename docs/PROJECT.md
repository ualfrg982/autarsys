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

**PLANIFICADO:** terminal, teclado y pantalla; directorios y `home`; crear, editar, eliminar, buscar y recorrer archivos (`tree`); apagado y reinicio; logo de arranque; beep; brillo y volumen; reproducción musical; configuración del nombre de usuario y contraseña; restauración de datos; colores e información del equipo.

**IMPLEMENTADO PARCIALMENTE:** terminal gráfica interactiva básica conectada al teclado PS/2 mediante mapas ES/US. Admite caracteres, espacio, Enter y Backspace con búfer editable de hasta 256 puntos Unicode, marcadores de sistema/usuario/consola y scroll automático por fila física. No hay shell, ejecución de comandos, historial ni scrollback. La lista de objetivos no debe interpretarse como funcionalidad plenamente disponible.

## Estado actual

El código fuente implementa la entrada del kernel, comprobación de revisión base de Limine, framebuffer RGB32, fuente Autarsys Mono 5×7 con códigos internos de 7 bits, conversión UTF-8, paleta lógica fija de 8 colores con fondo negro y primer plano seleccionable, renderizado 2× y terminal con ajuste horizontal, scroll de fila, marcadores de origen y edición básica, COM1 e infraestructura IRQ1 para teclado PS/2. Los eventos Unicode usan mapa ES (predeterminado) o US y se dibujan en la terminal. AFS, VFS, shell, gestión de memoria y almacenamiento siguen sin existir.

Consulta [ARCHITECTURE.md](ARCHITECTURE.md), [DECISIONS.md](DECISIONS.md) y [ROADMAP.md](ROADMAP.md) para detalles y estados.
