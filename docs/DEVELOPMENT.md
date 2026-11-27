# Flujo de desarrollo

1. Revisa `git status` y el código de la capa antes de editar.
2. Consulta `PROJECT.md`, `ARCHITECTURE.md`, `DECISIONS.md` y `ROADMAP.md`; para almacenamiento o seguridad, consulta también sus documentos dedicados.
3. Haz cambios pequeños y por capa. No introduzcas dependencia del kernel Linux ni accesos de hardware desde la shell.
4. El Makefile define `make kernel`, `make iso`, `make run`, `make run-uefi`, `make check-tools`, `make clean` y `make help`. Consulta `ENVIRONMENT.md` para dependencias y límites actuales.
5. No hay suite ni objetivo automatizado de pruebas. Si compilas o ejecutas QEMU, indica exactamente el comando y resultado; no infieras éxito.
6. Usa imágenes QEMU para futuras pruebas de escritura. No pruebes sobre discos físicos.
7. Preserva los cambios del usuario. No hagas commits ni pushes sin autorización explícita.

## Registro de validación documental

La auditoría que estableció esta documentación leyó el Makefile, el linker, la configuración Limine, fuentes, cabeceras y documentación. No ejecutó compilaciones, tests ni QEMU. El estado de implementación se basa en la presencia del código fuente, no en validación de runtime.
