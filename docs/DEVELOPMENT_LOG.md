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

## Validación de build y arranque UEFI

- **Estado Git antes de validar:** `main` sincronizada con `origin/main`, árbol limpio. No se hicieron commits, pushes ni cambios de código/configuración.
- **OVMF:** están presentes `/usr/share/OVMF/OVMF_CODE_4M.fd` y `/usr/share/OVMF/OVMF_VARS_4M.fd`. `run-uefi` seleccionó ambos y copió las variables a `build/OVMF_VARS.fd`.
- **`make kernel`:** código de salida 0, pero fue un no-op (`Nothing to be done`). Luego `make -B kernel` recompiló todas las unidades C y enlazó `build/autarsys.elf` correctamente con `cc`.
- **`make iso`:** código de salida 0. `xorriso` creó `build/autarsys.iso` y `limine bios-install` completó la instalación en la ISO. Limine y xorriso ya estaban disponibles localmente; no fue necesario descargar dependencias.
- **`make run-uefi`:** llegó a invocar QEMU con los ficheros OVMF seleccionados, pero terminó con código 2 porque QEMU informó `gtk initialization failed`. Esto es una limitación del backend gráfico de este entorno; no es un error de ruta OVMF.
- **Arranque alternativo de diagnóstico:** se ejecutó la misma VM QEMU/OVMF con `-display none` y monitor. COM1 registró `kernel entry reached`, `framebuffer and terminal initialised` y `milestone 0.1 reached. CPU halted safely.` Una captura del framebuffer de 1024×768 mostró la pantalla `AUTARSYS 0.1` y el prompt `autarsys>`.
- **Resultado:** compilación, generación de ISO y arranque UEFI hasta la terminal inicial validados. La interfaz gráfica de `make run-uefi` sigue sin validarse en esta sesión debido a GTK; no se validaron teclado, shell, filesystem ni otras funciones no implementadas.
- QEMU se cerró mediante el monitor. No se modificaron fuentes, Makefile ni configuración; los artefactos de build están bajo `build/`.
