# Autarsys Mono: charset y renderizado

## Fuente

**Autarsys Mono** es la fuente bitmap activa de la terminal: 128 glifos de 5×8. Sus vectores están en `kernel/console/font5x8_vectors.txt`; la tabla compilada está en `kernel/console/font5x8.c`, con constantes e interfaz en `include/autarsys/font.h`. La referencia visual nueva es `kernel/console/font5x8-16x.png`; no se compila como recurso. `kernel/console/font5x7.c` y sus vectores/imagen anteriores quedan como material obsoleto y no forman parte del build.

Cada glifo contiene ocho valores `uint8_t`, uno por fila. Solo se usan sus cinco bits bajos: el bit 4 dibuja la columna izquierda y el bit 0 la derecha; valor 1 significa primer plano. Los controles 0–7 tienen vectores vacíos. La tabla usa inicializadores designados por `AUTARSYS_CHAR_*`, y mayúsculas/minúsculas tienen entradas distintas. `font5x8_get(uint8_t)` devuelve ocho filas; valores mayores que 127 devuelven el glifo `?` (índice 79). La tabla conserva los índices 0–125; los índices 126 y 127 son ahora `MIDDLE_DOT` (·) y `TILDE` (~), respectivamente.

## Tabla de códigos internos

Los índices son códigos Autarsys, no ASCII ni posiciones Unicode. Los nombres C completos llevan el prefijo `AUTARSYS_CHAR_`.

| Índices | Asignación por índice |
|---|---|
| 0–7 | 0 NUL, 1 DEL, 2 SPACE, 3 LF, 4 BACKSPACE, 5 TAB, 6 CR, 7 ESC |
| 8–15 | 8 A, 9 LOWER_A, 10 B, 11 LOWER_B, 12 C, 13 LOWER_C, 14 D, 15 LOWER_D |
| 16–23 | 16 E, 17 LOWER_E, 18 F, 19 LOWER_F, 20 G, 21 LOWER_G, 22 H, 23 LOWER_H |
| 24–31 | 24 I, 25 LOWER_I, 26 J, 27 LOWER_J, 28 K, 29 LOWER_K, 30 L, 31 LOWER_L |
| 32–39 | 32 M, 33 LOWER_M, 34 N, 35 LOWER_N, 36 O, 37 LOWER_O, 38 P, 39 LOWER_P |
| 40–47 | 40 Q, 41 LOWER_Q, 42 R, 43 LOWER_R, 44 S, 45 LOWER_S, 46 T, 47 LOWER_T |
| 48–55 | 48 U, 49 LOWER_U, 50 V, 51 LOWER_V, 52 W, 53 LOWER_W, 54 X, 55 LOWER_X |
| 56–63 | 56 Y, 57 LOWER_Y, 58 Z, 59 LOWER_Z, 60 Ñ, 61 ñ, 62 Ç, 63 ç |
| 64–71 | 64 Á, 65 á, 66 É, 67 é, 68 Í, 69 í, 70 Ó, 71 ó |
| 72–79 | 72 Ú, 73 ú, 74 Ü, 75 ü, 76 ¡, 77 !, 78 ¿, 79 ? |
| 80–87 | 80 1, 81 2, 82 3, 83 4, 84 5, 85 6, 86 7, 87 8 |
| 88–95 | 88 9, 89 0, 90 ., 91 ,, 92 :, 93 ;, 94 -, 95 _ |
| 96–103 | 96 <, 97 >, 98 (, 99 ), 100 [, 101 ], 102 {, 103 } |
| 104–111 | 104 /, 105 \\, 106 ', 107 ", 108 *, 109 ×, 110 +, 111 = |
| 112–119 | 112 ^, 113 °, 114 $, 115 &, 116 €, 117 ¢, 118 %, 119 @ |
| 120–127 | 120 BOX_OUTLINE (cuadro vacío), 121 VERTICAL_LINE, 122 FULL_BLOCK, 123 CHECKERBOARD, 124 HASH (#), 125 NOT (¬), 126 MIDDLE_DOT (·), 127 TILDE (~) |

## Conversión de texto

`terminal_write(const char *)` y `terminal_write_line(const char *)` reciben cadenas UTF-8 terminadas en NUL. `kernel/console/charset.c` decodifica secuencias UTF-8 válidas y convierte los puntos de código soportados mediante `autarsys_code_from_unicode()`. Se admiten ASCII representado por la tabla, letras españolas (incluidas Ñ/Ç y vocales acentuadas), ¡ ¿ × ° € ¢ ¬ y ·. El resto se convierte a `?`. No se normaliza el caso. Tilde (~) se admite como ASCII. Para conservar intactas las asignaciones existentes del teclado ES, U+2665 y U+263B se mantienen como alias de entrada de `MIDDLE_DOT` y `TILDE`; ya no son glifos independientes. Los glifos gráficos 120–123 se envían por código interno; no se asignaron equivalencias Unicode adicionales.

`autarsys_try_code_from_unicode()` comparte esa misma tabla y permite detectar si un punto de código tiene mapeo explícito, sin convertirlo a `?`. `terminal_input_character(uint32_t)` lo usa para rechazar caracteres no soportados sin mover el cursor; las cadenas UTF-8 conservan su comportamiento de sustitución actual.

Una secuencia UTF-8 inválida produce `?` y consume un byte, de modo que siempre hay progreso. El decodificador comprueba cada byte de continuación antes de leer el siguiente y rechaza formas sobrelargas, sustitutos y valores fuera de Unicode. ASCII `|` se convierte al código `VERTICAL_LINE` (121). Como NUL termina las cadenas C, no se puede enviar dentro de `terminal_write`; para código 0 u otros códigos arbitrarios se usa `terminal_write_codes(codes, length)`.

## Códigos de control y API de terminal

`terminal_put_char(uint8_t)` procesa los controles antes de buscar un glifo: NUL, DEL y ESC no hacen nada; SPACE dibuja celda vacía y avanza; LF avanza línea; BACKSPACE retrocede si es posible y borra; TAB inserta cuatro espacios; CR vuelve a columna cero. No se interpretan secuencias ANSI. `terminal_write_codes()` procesa cada byte como código Autarsys con longitud explícita; los códigos 128–255 usan el glifo de reemplazo.

## Entrada interactiva

`terminal_input_character()` recibe un punto Unicode ya traducido por el mapa de teclado, lo convierte directamente a un código Autarsys y dibuja la celda con primer plano actual/fondo negro. El búfer fijo almacena puntos Unicode, con capacidad configurable `AUTARSYS_TERMINAL_INPUT_CAPACITY` (256 por defecto). Los caracteres sin mapeo o los recibidos al alcanzar la capacidad se ignoran sin cambiar pantalla ni cursor.

`terminal_input_backspace()` solo actúa si hay contenido en la entrada actual. El búfer fijo conserva los puntos Unicode, separadores LF de Shift+Enter y las coordenadas de sus celdas: Backspace borra la celda del último carácter visible incluso después de wrap o scroll, sin cruzar Enter ni borrar `<User> `; si el último elemento es un LF, lo elimina y restaura la posición previa cuando sigue visible. Los caracteres fuera de pantalla por scroll siguen ocupando longitud hasta que se eliminan. `terminal_input_submit()` conserva lo dibujado y entrega el bloque sin iniciar el prompt siguiente. Shift+Enter no limpia el búfer ni somete comandos; Enter confirma el bloque. No hay edición en medio de la línea, historial ni scrollback.

El cursor usa wrap pendiente: la última columna se dibuja y solo el siguiente carácter inicia la fila visual siguiente. Ese ajuste no es un salto lógico y no introduce marcador. Al avanzar fuera de la última fila, la terminal llama a `framebuffer_scroll_up()` para desplazar el framebuffer una altura física de celda (18 píxeles con escala 2×) y limpiar la banda inferior en negro. La copia recorre filas de arriba abajo para manejar regiones solapadas, copia solo los píxeles visibles y usa el pitch de cada fila; el padding no se interpreta como píxeles. La terminal calcula columnas y filas desde dimensiones reales (celda 12×18 con escala 2×). No conserva un framebuffer de celdas ni scrollback.

Los orígenes se marcan desde la terminal: `terminal_write_system[_line]()` añade `<Autarsys> `, `terminal_begin_input()` añade `<User> ` y `terminal_write_console[_line]()` añade `<> `. Los LF de salida empiezan una línea lógica nueva con el marcador correspondiente; los wraps visuales no repiten marcadores. El marcador no pertenece al búfer editable y la salida marcada conserva su longitud.

La separación es: fuente (`font5x8.c`) almacena patrones; charset (`charset.c`) convierte Unicode/UTF-8; terminal controla cursor, colores y controles; framebuffer (`framebuffer.c`) pinta píxeles físicos usando el pitch de Limine. COM1 continúa usando cadenas ASCII propias y no pasa por esta conversión.

## Paleta lógica y framebuffer RGB32

La terminal usa índices `uint8_t` de una paleta fija de ocho colores, definida en `include/autarsys/graphics.h` y convertida una sola vez por `graphics_color_to_rgb()` en `kernel/console/graphics.c`:

| Índice | Símbolo | RGB |
|---:|---|---|
| 0 | `AUTARSYS_COLOR_BLACK` | `0x000000` |
| 1 | `AUTARSYS_COLOR_WHITE` | `0xFFFFFF` |
| 2 | `AUTARSYS_COLOR_RED` | `0xFF0000` |
| 3 | `AUTARSYS_COLOR_GREEN` | `0x00FF00` |
| 4 | `AUTARSYS_COLOR_BLUE` | `0x0000FF` |
| 5 | `AUTARSYS_COLOR_YELLOW` | `0xFFFF00` |
| 6 | `AUTARSYS_COLOR_MAGENTA` | `0xFF00FF` |
| 7 | `AUTARSYS_COLOR_CYAN` | `0x00FFFF` |

`terminal_set_foreground()` selecciona el color de los siguientes caracteres; índices fuera de rango se ignoran y la conversión gráfica defensivamente devuelve negro. El fondo siempre es negro puro: los bits inactivos y separaciones de celda, `terminal_clear()` y el borrado al llegar al final vertical usan `AUTARSYS_COLOR_BLACK`. Cambiar primer plano no repinta lo dibujado ni guarda atributos por celda.

La paleta lógica no cambia el formato físico: el framebuffer recibe `uint32_t` RGB, 32 bits/cuatro bytes por píxel, coordenadas físicas, pitch y máscaras/desplazamientos de Limine. `graphics_color_to_rgb()` se llama antes de las funciones de dibujo; `pack_rgb()` sigue adaptando RGB a las máscaras reales.

## Escalado 2×

`AUTARSYS_PIXEL_SCALE` se define una sola vez en `include/autarsys/graphics.h`. Las coordenadas lógicas de glifo/celda se convierten a bloques físicos de 2×2. El glifo mide 10×16 píxeles físicos; la celda lógica mide 6×9 con una columna y una fila de separación, por tanto su celda física es 12×18. La resolución provisional solicitada a Limine es 1200×720×32; caben 100 columnas y 40 filas. `terminal_init()` calcula filas/columnas desde el ancho/alto real del framebuffer. `framebuffer_put_pixel()` mantiene su contrato de coordenadas físicas; `framebuffer_fill_rect()` también recibe coordenadas físicas y recorta rectángulos al borde, incluidos los restos de resoluciones que no sean múltiplos de 12×18.
