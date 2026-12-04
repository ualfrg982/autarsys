# Registro de desarrollo

## Inicio de documentación permanente

- **Estado Git observado:** rama `main`, un commit por delante de `origin/main`; árbol de trabajo limpio. El commit local existente cambia a ejecutable `scripts/install-deps-wsl.sh`; se preservó.
- **Auditoría:** inspeccionados archivos del repositorio, código C y cabeceras de Autarsys, README, Makefile, linker, configuración Limine y documentación.
- **IMPLEMENTADO según el código:** entrada Limine base revision 3, validación de framebuffer RGB 32 bpp, renderizado de texto mediante fuente 5x7, terminal framebuffer estática, diagnóstico COM1 y primitivas básicas de memoria/string.
- **Límite observado:** tras imprimir `autarsys>`, `kmain` ejecuta `cli; hlt` indefinidamente. No hay teclado, shell ni comandos.
- **Ausencias constatadas:** GDT/IDT propias, excepciones, interrupciones, timer, gestión de memoria, VFS, AFS, capa de bloques, almacenamiento, cifrado y drivers funcionales para teclado/USB/audio.
- **Build y ejecución:** no se ejecutó compilación, suite de pruebas ni QEMU durante este registro. El repositorio no define suite u objetivo de pruebas automatizadas.
- **OVMF:** se informó de fallo previo buscando `/usr/share/OVMF/OVMF_CODE_4M.fd`. El archivo estaba presente al auditar, pero no se reprodujo el objetivo; estado pendiente de verificación.

Este registro inicial refleja inspección estática y no afirma que el kernel compile o arranque correctamente.

## Autarsys Mono, charset interno y escalado

- **Estado Git antes de esta tarea:** estaban presentes cambios previos del usuario en `docs/DEVELOPMENT_LOG.md` y `docs/ROADMAP.md`, y los archivos nuevos `font5x7_vectors.txt`, `font5x7-16x.png` y `font5x7-16x.png:Zone.Identifier`. Se conservaron los vectores, la referencia visual, su metadato y los cambios documentales previos.
- **Vectores:** validación previa a generar la fuente encontró exactamente 128 índices únicos (0–127), siete valores por vector y rango 0–31. Los inicializadores designados se generaron leyendo esos valores, sin copiar la tabla anterior ni sintetizar patrones.
- **Implementación:** `font.h` declara 128 códigos simbólicos y dimensiones/nombre; `font5x7.c` contiene la tabla indexada y reemplaza códigos fuera del rango con `?` (79). `charset.c` separa conversión UTF-8/Unicode de la fuente; `terminal.c` ofrece `terminal_put_char` y `terminal_write_codes`, mantiene controles, y `terminal_write`/`terminal_write_line` interpretan UTF-8. UTF-8 inválido genera `?` y avanza un byte.
- **Renderizado:** escala global 4× en `graphics.h`; cada celda ocupa 24×32 píxeles físicos. `framebuffer_fill_rect` respeta coordenadas físicas, pitch y recorta en los bordes. El framebuffer conserva `framebuffer_put_pixel` sin cambio de contrato.
- **Integración:** `main.c` ajustó el marco inicial a la cantidad de columnas disponible. ASCII `|` se convierte a `VERTICAL_LINE`. `kernel/arch/x86_64/serial.c` no se modificó.
- **Pruebas temporales de host:** harness compilado contra las fuentes reales con `-Wall -Wextra -Werror -fsanitize=address,undefined`. Comprobó todos los vectores frente al archivo original, fallback 128/255, mapa ASCII y Unicode, mayúsculas/minúsculas, entradas UTF-8 inválidas/truncadas, equivalencia UTF-8/códigos directos, LF/CR/TAB/BS/NUL/DEL/ESC, orientación y bloques 4×4, clipping y padding del pitch. Pasó con `ASAN_OPTIONS=detect_leaks=0`; LeakSanitizer falló en este entorno bajo ptrace antes de repetir con esa opción. El harness quedó en `/tmp`, no en el repositorio.
- **Build y ELF:** `make clean && make kernel` terminó con código 0. `readelf -h -l -S build/autarsys.elf` confirmó ELF64 x86-64 y segmentos de enlace; `nm -n` mostró los símbolos nuevos.
- **ISO:** el primer `make iso` falló porque el sandbox no resolvía `github.com`. Tras autorizar la descarga de Limine v12.9.6, `make iso` terminó con código 0 y `limine bios-install` finalizó.
- **QEMU:** `make run-uefi` aún falla con `gtk initialization failed`. La misma ISO arrancó usando QEMU/OVMF con `-display none`; COM1 confirmó entrada al kernel y terminal inicializada. Una captura de framebuffer confirmó el arranque normal. Otro kernel e ISO diagnósticos, generados solo bajo `build/`, mostraron los códigos imprimibles 8–127 en cuadrícula; serial confirmó el rango presentado. Ambos procesos QEMU se cerraron desde su monitor.
- **Limitaciones:** el entorno GTK de `make run-uefi` no quedó validado. No se implementó teclado, shell, scroll ni ANSI. Los códigos gráficos 120–123 se envían por API interna, sin equivalentes Unicode.

## Cambio de escala a 3×

- Se cambió `AUTARSYS_PIXEL_SCALE` de 4 a 3 en `include/autarsys/graphics.h` y se actualizaron arquitectura, decisiones, proyecto, roadmap y la guía de charset/renderizado.
- La celda lógica 6×8 ocupa ahora 18×24 píxeles físicos; el glifo 5×7 ocupa 15×21. El cálculo de filas/columnas y el recorte siguen siendo dinámicos.
- `make kernel` inicialmente no recompiló porque el Makefile no registra dependencias de cabeceras. `make -B kernel` reconstruyó todas las unidades y enlazó `build/autarsys.elf` correctamente.
- Las capturas y pruebas de la entrada anterior validaron 4×; no representan visualmente este ajuste posterior. ISO y QEMU no se volvieron a ejecutar para el cambio 3×.

## Paleta fija de 8 colores y escala 2×

- Se añadió una tabla única de conversión de índices `uint8_t` a RGB32 en `kernel/console/graphics.c`; índices inválidos devuelven negro y el setter de terminal los ignora.
- La terminal conserva solo el índice de primer plano, usa negro fijo para fondo, limpieza y borrado al final vertical, y deja intactos los píxeles ya dibujados cuando cambia el primer plano. Se retiró `terminal_set_colors()` y `terminal_clear()` ya no acepta un fondo arbitrario.
- El framebuffer continúa RGB32 físico y adapta los valores con las máscaras/desplazamientos de Limine. La escala se cambió a 2×; glifo 10×14, celda 12×16, que a 1024×768 permite 85×48 celdas.
- **Build:** `make -B kernel` recompiló y enlazó el ELF con código 0 y sin advertencias. `make iso` terminó correctamente.
- **Harness temporal:** verificó los ocho índices RGB, fallback seguro de 8/255, colores de primer plano futuros sin repintar caracteres previos, negro de fondo/limpieza, celdas 12×16, posición tras 85 columnas, dimensiones 85×48 y padding del pitch. Compilado con `-Wall -Wextra -Werror -fsanitize=address,undefined`; pasó con LeakSanitizer desactivado por el problema de entorno ya descrito.
- **QEMU:** `make run-uefi` falló al inicializar GTK. La misma ISO arrancó con QEMU/OVMF y `-display none`; COM1 confirmó kernel y terminal inicializados. Captura framebuffer 1024×768 comprobó fondo negro, escala 2× y líneas visibles en cian, verde, blanco y amarillo. Se cerró QEMU desde su monitor.
- `kernel/console/framebuffer.c` y `include/autarsys/framebuffer.h` no se modificaron: el contrato RGB32, pitch, coordenadas físicas y máscaras Limine se conserva.

## Validación de build y arranque UEFI

- **Estado Git antes de validar:** `main` sincronizada con `origin/main`, árbol limpio. No se hicieron commits, pushes ni cambios de código/configuración.
- **OVMF:** están presentes `/usr/share/OVMF/OVMF_CODE_4M.fd` y `/usr/share/OVMF/OVMF_VARS_4M.fd`. `run-uefi` seleccionó ambos y copió las variables a `build/OVMF_VARS.fd`.
- **`make kernel`:** código de salida 0, pero fue un no-op (`Nothing to be done`). Luego `make -B kernel` recompiló todas las unidades C y enlazó `build/autarsys.elf` correctamente con `cc`.
- **`make iso`:** código de salida 0. `xorriso` creó `build/autarsys.iso` y `limine bios-install` completó la instalación en la ISO. Limine y xorriso ya estaban disponibles localmente; no fue necesario descargar dependencias.
- **`make run-uefi`:** llegó a invocar QEMU con los ficheros OVMF seleccionados, pero terminó con código 2 porque QEMU informó `gtk initialization failed`. Esto es una limitación del backend gráfico de este entorno; no es un error de ruta OVMF.
- **Arranque alternativo de diagnóstico:** se ejecutó la misma VM QEMU/OVMF con `-display none` y monitor. COM1 registró `kernel entry reached`, `framebuffer and terminal initialised` y `milestone 0.1 reached. CPU halted safely.` Una captura del framebuffer de 1024×768 mostró la pantalla `AUTARSYS 0.1` y el prompt `autarsys>`.
- **Resultado:** compilación, generación de ISO y arranque UEFI hasta la terminal inicial validados. La interfaz gráfica de `make run-uefi` sigue sin validarse en esta sesión debido a GTK; no se validaron teclado, shell, filesystem ni otras funciones no implementadas.
- QEMU se cerró mediante el monitor. No se modificaron fuentes, Makefile ni configuración; los artefactos de build están bajo `build/`.

## IRQ1 y recepción de scancodes PS/2

- **Auditoría previa:** el árbol ya contenía cambios locales de paleta/escala y documentación; se conservaron. No había E/S de puertos común, IDT, PIC, ensamblador de interrupciones ni teclado funcional. `serial.c` tenía su propia pareja `inb/outb`, que se migró a la abstracción común.
- **Implementación:** se añadieron `io_in8/io_out8/io_wait`, IDT de 256 puertas con fallback seguro, stub IRQ1 en ensamblador, remapeo PIC `0x20/0x28` con todas las IRQ enmascaradas, inicialización acotada del i8042 y cola SPSC de 128 bytes con descartes contabilizados. Se configura traducción Set 1 y solo IRQ1 se habilita tras completar inicialización. El bucle usa `cli` + comprobación + `sti; hlt` para evitar dormir con bytes pendientes.
- **Build:** `make -B kernel` terminó con código 0, enlazó las fuentes C y `.S` y no emitió advertencias. `make iso` terminó con código 0 y `limine bios-install` completó la ISO.
- **Arranque y teclado QEMU:** se arrancó la ISO en QEMU q35 tanto por BIOS como por UEFI/OVMF, con `-display none` y el monitor QEMU estándar. COM1 confirmó la entrada al kernel, framebuffer/terminal y la inicialización IDT/PIC/PS/2. Mediante `sendkey a` se observaron `0x1E` y `0x9E`; dos pulsaciones produjeron ambos pares make/break, sin pérdida en esa prueba corta.
- **Alcance de validación:** el arranque UEFI con OVMF y la recepción IRQ1 del teclado virtual quedaron validados automatizadamente. No se probó entrada física en una ventana gráfica, saturación de la cola ni hardware PS/2 físico. No se afirma decodificación de teclas, caracteres, layout ES/US ni escritura gráfica.

## Decodificador Set 1 y mapas de teclado ES/US

- **Auditoría:** el árbol estaba limpio al iniciar esta fase. `keyboard_try_pop_scancode()` solo se consumía desde `main.c`; la terminal ya convertía UTF-8/Unicode a Autarsys Mono, con soporte para `ñ/Ñ`, `ç/Ç`, signos y puntuación. No se modificaron IRQ1, PIC, IDT ni controlador PS/2.
- **Implementación:** se separaron identificadores físicos (`keycodes.h`), decodificador Set 1 (`scancode_set1.c`), estado y API (`keyboard.c`) y mapas (`keymap.c`). Make/Break, E0, secuencia Pause E1 y secuencias Print Screen se consumen sin tratar los bytes como caracteres. Se soportan Shift izquierdo/derecho independientes, Caps Lock por flanco, y estados separados para Ctrl/Alt izquierdo/derecho. Ctrl/Alt bloquean caracteres y acciones.
- **Mapas:** ES es el predeterminado desde `include/autarsys/config.h`; US se puede seleccionar cambiando esa constante de configuración. Ambos producen puntos Unicode `uint32_t`; Enter y Backspace son eventos de acción. Se admiten letras, Ñ/ñ, Ç/ç en ES, espacio, números y un conjunto reducido de signos disponibles en Autarsys Mono. No se implementan AltGr, teclas muertas, acentos compuestos ni escritura en la terminal.
- **Prueba host-side temporal:** se compiló un harness contra los módulos reales con `-Wall -Wextra -Werror -fsanitize=address,undefined`. Pasó las 26 letras, ES/US y signos, números, ñ/Ñ y ç/Ç con Caps/Shift, matriz Shift/Caps, ambos Shift, Ctrl/Alt izquierdo/derecho, Enter/Backspace/Space, Make/Break, repetición, E0 desconocido, flechas extendidas, Print Screen y Pause válidos/malformados. El harness reside en `/tmp`, no en el repositorio.
- **Build e ISO:** `make -B kernel` y `make iso` terminaron correctamente; `nm -u build/autarsys.elf` no mostró símbolos externos indefinidos y `git diff --check` pasó.
- **QEMU UEFI/OVMF:** el arranque headless llegó al bucle de eventos. Mediante el monitor se comprobaron `a/A`, Caps Lock, `ñ/Ñ`, fila numérica (`2` y `"`), coma/`;`, punto/`:`, la posición ES de apóstrofo/`?`, espacio, Enter y Backspace por COM1. Una primera lista usó alias inválidos `period` y `space`; se repitió con `dot` y `spc`, que generaron punto, dos puntos y espacio correctamente.
- **Configuración US:** harness host-side adicional compilado con `-DAUTARSYS_KEYBOARD_LAYOUT_DEFAULT=AUTARSYS_KEYBOARD_LAYOUT_US`; comprobó que la posición física de `ñ` produce `;`/`:` y que las letras siguen en QWERTY.
- **Pendiente:** no se probó un teclado físico en una ventana gráfica. Tampoco se integran eventos con la terminal; AltGr, teclas muertas, composición de acentos, navegación, keypad, desbordamiento de cola y layouts distintos de ES/US siguen fuera de esta fase.

## Entrada interactiva básica de terminal

- **Implementación:** se añadió `autarsys_try_code_from_unicode()` para reutilizar el mapa de charset y detectar puntos sin glifo. La terminal ahora acepta Unicode directamente, almacena hasta 256 puntos por defecto, dibuja celdas con el renderizador existente y proporciona operaciones específicas de Enter y Backspace. El backspace cruza filas visuales, pero no el límite lógico de Enter; el texto previo/prompt queda protegido por la longitud del búfer. El borrado automático de pantalla reinicia el búfer cuando elimina sus celdas.
- **Integración:** el bucle principal consume los eventos del teclado, los despacha a la terminal y deja de registrar eventos de usuario por COM1. Conserva `cli`/drenado/`sti; hlt` para evitar carreras de espera. No se modificaron teclado, mapas, PS/2, IRQ, framebuffer, escala ni fuente.
- **Host-side:** harness temporal con framebuffer simulado y ASan/UBSan pasó conversión soportada/no soportada, prompt intacto, texto, ñ, espacio, wrapping, backspace vacío y múltiple, Enter vacío/con texto, capacidad 256 y sincronización al limpiar al final de pantalla.
- **Build e ISO:** `make -B kernel` compiló/enlazó sin advertencias; `make iso` terminó correctamente. `nm -u build/autarsys.elf` no mostró símbolos externos y `git diff --check` pasó.
- **QEMU UEFI/OVMF:** arranque headless por Limine exitoso. Con el monitor se enviaron `a`, `b`, espacio, semicolon ES (ñ), Backspace, Enter y Shift+A. Una captura `screendump` del framebuffer mostró `autarsys> ab` y `A` en la siguiente línea; la ñ fue introducida y borrada antes de capturar. COM1 solo contiene mensajes de arranque, sin eventos de usuario.
- **Pendiente:** no se hizo prueba con teclado físico en una ventana gráfica. No hay shell, prompt nuevo tras Enter, scroll, historial ni edición fuera del final de línea.

## Subfase A — consolidación de terminal

- **Implementación:** se corrigió el cursor horizontal con wrap pendiente: la última columna se dibuja y solo el siguiente carácter pasa a la fila siguiente. Enter/LF siguen siendo saltos lógicos distintos del ajuste visual.
- **Scroll:** se añadió `framebuffer_scroll_up()` para copiar píxeles visibles una altura de celda física, fila por fila y de arriba abajo para manejar solapamiento. Cada fila usa su pitch; la banda inferior se limpia en negro. La terminal calcula columnas y filas desde dimensiones físicas reales.
- **Edición:** el búfer mantiene sus 256 puntos Unicode y registra coordenadas de celda. El scroll actualiza o invalida posiciones fuera de pantalla; Backspace borra la última celda visible sin borrar marcadores ni contenido previo.
- **Marcadores:** se añadieron APIs de salida `<Autarsys>`, `<>` y entrada `<User>`. El LF explícito reinicia el marcador lógico, el wrap visual no. Enter confirma la línea y prepara el siguiente `<User> `; no se implementa interpretación de comandos.
- **Build/ELF/ISO:** `make -B kernel` recompiló y enlazó sin advertencias; `make iso` finalizó con xorriso y `limine bios-install`. `nm -u build/autarsys.elf` no mostró símbolos externos indefinidos; `git diff --check` pasó.
- **Harness host-side temporal:** compilado contra terminal, charset, fuente, gráficos y framebuffer reales con `-Wall -Wextra -Werror -fsanitize=address,undefined`. Verificó última columna, carácter posterior, fila exacta seguida de LF, scroll de varias filas, padding pitch sin alteración, limpieza de banda inferior, marcadores multilínea, ausencia de marcador en wrap, preservación de búfer ante salida de consola, Backspace tras scroll, Ñ/ñ, capacidad 256 y Enter. Pasó; el harness reside en `/tmp`.
- **QEMU UEFI:** la ISO arrancó con OVMF en modo headless; COM1 confirmó inicialización. El monitor envió letras, espacio, Backspace, Enter y mayúscula; la captura del framebuffer mostró `<Autarsys>`, `<User>`, `ab` y `A` en la línea posterior. Una segunda ejecución envió 55 Enter y la captura mostró la pantalla desplazada con marcadores `<User>` nuevos, sin restos visibles en la banda inferior.
- **Alcance pendiente:** no se probó teclado físico ni QEMU con backend gráfico GTK. La escritura a través del límite de pantalla con una línea editable se ejercitó en el harness framebuffer host-side; el QEMU real verificó scroll mediante Enter. No se implementan intérprete, comandos ni historial.

## Subfase B — parser y registro de comandos

- **Implementación:** `terminal_input_submit()` copia hasta la capacidad indicada los puntos Unicode confirmados, informa longitud, mantiene el texto visible y cierra la edición sin mostrar el prompt siguiente. La terminal solo abre una entrada nueva cuando el consumidor llama a `terminal_begin_input()` tras procesar.
- **Parser:** `command_parse_line()` ofrece vistas Unicode con longitud; espacio/tab delimitan tokens, se omiten los extremos y se preserva el tramo de argumentos con separadores internos. Nombres de comando se comparan directamente contra identificadores ASCII y de forma sensible a mayúsculas.
- **Registro/despacho:** tabla estática configurable (32 por defecto), validación de nombres/metadatos, duplicados y capacidad; consulta por nombre e índice. El intérprete valida cardinalidad, llama al manejador y centraliza los mensajes exactos `Not a command.` e `Invalid parameter.`. El arranque no registra comandos integrados.
- **Pruebas host-side:** harness temporal ASan/UBSan pasó vacío/espacios/tabs, Unicode en tokens y argumentos, secuencias de espacios, capacidad de línea próxima a 256, nombres/duplicados/registro lleno, consulta por índice, min/max, despacho ficticio y ambos errores. Los stubs y comandos ficticios viven en `/tmp`, no en el kernel.
- **Harness host-side:** pruebas temporales ASan/UBSan contra parser/registro/intérprete pasaron entradas vacías y con whitespace, límites de argumentos, spans Unicode y `argument_text` intacto, línea de 254 puntos, validación de nombres/metadatos, duplicados, capacidad llena, consulta por índice, despacho, rechazo semántico y mensajes exactos. Un harness de terminal framebuffer simulado verificó capacidad de submit insuficiente sin consumir la línea, copia exacta de `a`/`ñ`, conservación visual y ausencia de prompt antes del procesamiento; después simuló el error de consola y un único prompt nuevo.
- **Build/ELF/ISO:** `make -B kernel` recompiló el kernel e incluyó los tres módulos nuevos sin advertencias. `make iso` y `limine bios-install` finalizaron correctamente. `nm -u build/autarsys.elf` quedó vacío; `git diff --check` pasó.
- **QEMU UEFI:** la ISO arrancó con OVMF headless y COM1 confirmó IDT/PIC/PS2 listos. El monitor envió una línea no vacía, Enter y Enter vacío. La captura mostró `<> Not a command.` después de la entrada, seguido del prompt; Enter vacío no produjo error y abrió otra entrada. En otra sesión se enviaron 55 Enter para forzar scroll y luego `a`, Backspace y `b`; la captura terminó con `<User> b`, confirmando que el teclado/edición siguen activos después del scroll. Las capturas fueron de framebuffer QEMU; no se usó GTK ni teclado físico.
- **Estado de alcance:** no se registró ningún comando integrado en el kernel. No se implementan comillas/escapes, tuberías, redirecciones, historial, autocompletado ni ejecución de programas.

## Subfase C — comandos integrados

- **Implementación:** se añadieron `test`, `say`, `clear`, `color`, `info` y `help` como manejadores separados registrados mediante `builtin_commands_init()`. El intérprete y el parser existentes conservan el despacho y los errores genéricos.
- **Comportamiento:** `test` recorre exclusivamente los códigos internos 8–127 en filas de ocho; no incluye SPACE, que pertenece a la fila de control 0–7. `say` escribe el tramo Unicode original conservando espacios; `clear` limpia y conserva el primer plano; `color` admite `white`, `red`, `green`, `blue`, `yellow`, `magenta` y `cyan` (negro reservado al fondo); `info` comparte las cuatro líneas del banner de arranque; `help` obtiene metadatos recorriendo el registro.
- **Refactor:** el banner se centralizó en `system_banner.c`, con salida marcada de sistema en el arranque y marcada de consola para `info`. Se añadieron interfaces de terminal para emitir spans Unicode y códigos internos sin recodificaciones intermedias.
- **Pruebas host-side:** un harness temporal compilado con `-Wall -Wextra -Werror -fsanitize=address,undefined` pasó registro/orden/metadatos, recorrido de los 120 códigos 8–127 de la tabla (sin SPACE), Unicode y espacios dobles en `say`, errores, siete colores permitidos, rechazo de negro sin cambio de estado, `clear`, banner compartido y `help` dinámico ante un registro adicional. Otro harness con framebuffer simulado pasó límites, wrap, scroll respetando pitch con padding, marcadores, edición/backspace y capacidad de entrada.
- **Build/ISO/ELF:** `make -B kernel` y `make iso` terminaron correctamente. `nm -u build/autarsys.elf` no mostró símbolos indefinidos; `git diff --check` pasó.
- **QEMU UEFI/OVMF:** la ISO se arrancó en QEMU headless y la pantalla se capturó mediante QMP. Las capturas verificaron `help`, `say Hola, España`, cambio a azul, `info`, la tabla `test`, `color black` y su error, `say` sin argumento y su error, un comando desconocido y `clear`. Tras `clear` quedó un único prompt `<User> `; COM1 confirmó el arranque y no recibió el texto de usuario. La captura de `info` mostró el banner con el mismo contenido y orden que al iniciar, con el color seleccionado. No se usó GTK ni teclado físico.
- **Alcance pendiente:** no se implementan historial, autocompletado, shell avanzado, persistencia de configuración ni otros comandos integrados. Los harnesses son temporales en `/tmp`, no forman parte del kernel.

## Ampliación de mapas y cancelación cooperativa — 2026-12-01

- **Teclado:** Alt izquierdo y AltGr derecho (`E0 38`) ahora mantienen estados independientes. Alt izquierdo suprime escritura; AltGr selecciona tercer/cuarto nivel. Set 1 añade la posición ISO española `0x56` para `<`/`>`. Se completaron mapas ES/US sin cambiar el charset ni la fuente; cada salida de carácter de la matriz probada existe en `charset.c`.
- **Composición:** ES usa la posición física de acento junto a P; US reutiliza la tecla grave junto a 1. Se añadieron solo agudo para a/e/i/o/u y mayúsculas, y diéresis para u/U. Una composición no imprime hasta la tecla siguiente; Backspace cancela sin borrar el carácter anterior, Enter/Escape cancelan y se procesan, y otro dead key reemplaza el pendiente.
- **Escape/cancelación:** Escape es evento y no carácter. El contexto de comando ofrece `command_context_should_cancel()` y `AUTARSYS_COMMAND_INTERRUPTED`; el intérprete imprime `<> Process interrupted.`. `test`, `help`, `info`, `say`, `clear` y `color` consultan en sus puntos seguros. Durante el comando, el callback drena y descarta entrada ordinaria; el bucle vacía lo pendiente antes del siguiente prompt. IRQ1 y la cola SPSC mantienen su rol de productor, sin ejecución de comandos en interrupción.
- **Harnesses host-side temporales:** ASan/UBSan pasó transiciones Set 1 de Alt izquierdo/derecho en ambos órdenes, AltGr, Escape y los eventos de liberación; las cinco vocales agudas ES minúsculas/mayúsculas, diéresis `ü/Ü`, tecla muerta reemplazada, consonante/símbolo/espacio, Backspace, Enter y Escape durante composición; además composición US bajo `AUTARSYS_KEYBOARD_LAYOUT_US`. El callback determinista canceló un comando ficticio y el intérprete emitió una sola interrupción. La matriz probó 436 salidas de caracteres de ambos mapas, todas reconocidas por el charset, y los ocho niveles dead-key esperados. Los harnesses se guardaron en `/tmp`.
- **Build/ISO/ELF:** `make -B kernel` recompiló el kernel sin advertencias; `make iso` completó y ejecutó `limine bios-install`. `nm -u build/autarsys.elf` quedó vacío y `git diff --check` pasó.
- **QEMU UEFI:** la ISO arrancó con QEMU q35/OVMF headless; COM1 confirmó entrada al kernel e inicialización del teclado. El monitor QEMU y capturas del framebuffer mostraron entrada PS/2, incluyendo `ñ` ES y `@` AltGr. No se validó visualmente el layout US ni la cancelación Escape en un comando largo; esta última se comprobó determinísticamente host-side. El monitor HMP no permitió sincronizar una pulsación de Escape con fiabilidad sobre los comandos breves actuales.
- **Archivos preservados:** no se modificaron fuente, charset, escala, paleta, terminal visual ni protocolo IRQ1; no se hicieron commits.
# Ajustes de teclado y consulta del charset

- **IMPLEMENTADO:** Alt izquierdo y AltGr derecho mantienen estados físicos separados y acceden al mismo nivel alternativo del mapa; Ctrl izquierdo/derecho y Shift izquierdo/derecho se agregan en estados equivalentes.
- **IMPLEMENTADO:** Shift+Espacio emite un evento de salto visual atendido por la terminal sin entregar una línea al intérprete. `command` muestra `Which one?`; `char [character]` informa el nombre simbólico para un único punto Unicode presente en el charset.
- **IMPLEMENTADO:** mapa ES ajustado para los símbolos indicados; U+25A1/U+2502/U+2588/U+2592 son alias de los glifos gráficos ya existentes. Renombrados los identificadores internos de Ñ a `N_TILDE`.
- **Validación:** no se ejecutaron pruebas ni compilaciones, según el alcance solicitado. Se revisó el diff y las referencias editadas.

## Corrección de composición de teclado

- **Causa corregida:** una tecla no asignada en el nivel activo no emitía evento y dejaba `pending_dead_key` activo. La siguiente tecla imprimible podía recibir una composición inesperada, dando la impresión de que varias asignaciones se habían desplazado.
- **Cambio:** una pulsación no modificadora sin traducción ahora cancela la composición pendiente; las transiciones de modificadores y sus liberaciones no la cancelan, para permitir mantener Shift durante la composición.
- **Validación ejecutada:** harness host-side con ASan/UBSan para agudo+`a` → `á`, Shift+diéresis+`U` → `Ü`, cancelación tras tecla alternativa sin asignación, liberación/restablecimiento de Alt y Shift+Espacio. `make -B kernel` y `make iso` finalizaron correctamente. QEMU UEFI arrancó hasta el bucle de entrada; no se realizó comprobación visual interactiva de caracteres.

## Cambio del atajo de salto de línea

- **IMPLEMENTADO:** el salto visual que antes se activaba con Shift+Espacio ahora se activa con Shift+Enter. Enter sin Shift mantiene la confirmación y el procesamiento normal de la línea; Shift+Espacio vuelve a introducir un espacio.
- **Validación:** no se ejecutaron pruebas ni compilaciones para este cambio puntual.

## Comando de reinicio

- **IMPLEMENTADO:** se añadió `reboot` sin argumentos y se registró junto con los demás built-ins. El manejador muestra una respuesta breve y llama a `system_reboot()`; no se abre un nuevo prompt.
- **Arquitectura:** la capa x86-64 solicita reset por i8042 con espera acotada y recurre a un triple fault si el controlador no reinicia la CPU. La operación queda fuera del módulo de comandos.
- **Validación:** `make -B kernel` y `make iso` finalizaron correctamente. QEMU UEFI arrancó la ISO; con `-no-reboot`, la secuencia de teclado `reboot` + Enter terminó la instancia tras solicitar el reset. No se comprobó visualmente el mensaje en pantalla.

## Despacho secuencial de líneas de comandos

- **IMPLEMENTADO:** Shift+Enter conserva un LF dentro de la entrada editable en vez de vaciarla. Enter somete todo el bloque; el intérprete divide por LF y ejecuta las líneas no vacías secuencialmente. Un LF inicial y las líneas vacías se ignoran. Los comandos desconocidos y los parámetros inválidos muestran su error y no interrumpen el resto; Escape sigue deteniendo el bloque si cancela un comando activo.
- **Edición:** Backspace elimina un LF pendiente y restaura la posición anterior si continúa visible. Un bloque que termina en LF no provoca un avance de fila adicional al someterse.
- **Documentación:** se actualizaron la guía de comandos, guía de desarrollo, arquitectura, decisiones, proyecto, roadmap y descripción de terminal/renderizado.
- **Validación:** `make -B kernel` completó correctamente, sin advertencias. No se ejecutó ISO ni QEMU en esta modificación.

## Comandos `record` y `play`

- **IMPLEMENTADO:** `record` muestra `Recording...` y arma la captura de la siguiente entrada no vacía confirmada. El intérprete copia hasta 256 puntos Unicode (incluidos separadores LF) y después ejecuta esa misma secuencia. Una nueva captura reemplaza la previa y también puede contener comandos inválidos.
- **IMPLEMENTADO:** `play` solicita el reenvío secuencial de las órdenes guardadas; las salidas vuelven a producirse al ejecutarlas, no se almacenan. Sin grabación muestra `No command recorded.`. Se evita recursión si el bloque guardado contiene `play`.
- **Arquitectura:** callbacks en `autarsys_command_context_t` conectan manejadores con control de captura/reproducción del intérprete; no se invoca recursivamente el intérprete desde los built-ins.
- **Validación:** `make -B kernel` completó correctamente sin advertencias; `nm -u build/autarsys.elf` no mostró símbolos sin resolver y `git diff --check` pasó. No se generó ISO ni se ejecutó QEMU.

## Fuente Autarsys Mono 5×8 y resolución provisional

- **Implementado:** `font5x8.c` se genera a partir de los vectores añadidos y sustituye a la fuente 5×7 en el Makefile. El archivo antiguo queda obsoleto y fuera del build. Se actualizaron la interfaz y la altura a ocho filas; fuente y charset mantienen los índices anteriores excepto 126 `MIDDLE_DOT` y 127 `TILDE`. Los mapas de teclado no se modificaron; U+2665/U+263B siguen como alias de entrada para sus dos asignaciones ES existentes y dibujan los glifos nuevos.
- **Vectores:** revisión de `font5x8_vectors.txt` encontró 128 índices únicos (0–127), ocho valores por glifo y valores entre 0 y 31. La tabla C se generó preservando los valores de ese archivo.
- **Terminal:** con un píxel lógico de separación y escala 2×, el glifo físico mide 10×16 y la celda 12×18. Limine solicita provisionalmente 1200×720×32, equivalente a 100 columnas por 40 filas.
- **Comando `test`:** documentación corregida: imprime solo códigos 8–127, 120 glifos en quince filas; no imprime SPACE (índice 2) ni ningún otro código 0–7.
- **Validación:** los vectores y la tabla C se compararon índice por índice; los 128 patrones coinciden exactamente. `make -B kernel` completó sin advertencias; la ISO y QEMU quedan pendientes.
