# Flujo de desarrollo recomendado

1. Cambia una sola capa cada vez.
2. Ejecuta `make clean && make kernel` después de cambios de bajo nivel.
3. Comprueba el ELF con `readelf -h -l -S build/autarsys.elf` y `nm -n build/autarsys.elf`.
4. Cuando haya ISO disponible, prueba primero con `make run-uefi`.
5. Usa COM1 para mensajes de depuración, no para escribir directamente sobre la pantalla.
6. Reproduce errores en QEMU antes de probar en el portátil físico.
7. No uses aún una memoria USB ni un disco físico como destino de escrituras: el driver de bloques y el VFS todavía no existen.

## Qué confirma el build actual

`make kernel` compila y enlaza el ELF x86-64 de forma freestanding. El script de enlace separa las solicitudes de Limine en un segmento `RW`, el código en `RX`, los datos constantes en `R` y los datos mutables en `RW`.

El entorno de esta generación no dispone de QEMU, xorriso ni acceso de red para descargar Limine; por tanto, el ISO y el arranque en emulador aún deben validarse en el equipo de desarrollo después de instalar las dependencias.
