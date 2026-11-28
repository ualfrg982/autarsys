# Autarsys — punto de partida

Autarsys es un sistema operativo educativo x86-64 desarrollado desde cero. El objetivo es un sistema cerrado, de un único usuario, con kernel monolítico sencillo, CLI propia y un sistema de archivos propio. No pretende ser compatible con Linux ni ejecutar aplicaciones de otros sistemas.

> **Estado del código:** hito 0.1 con recepción inicial de scancodes. El kernel freestanding arranca mediante Limine y dibuja una terminal gráfica básica. La infraestructura PS/2 recibe bytes Set 1 por IRQ1, los almacena y los informa por COM1; aún no los convierte a caracteres ni interactúa con la terminal. No hay shell, AFS, VFS ni controladores de almacenamiento.

## Decisiones actuales

- Arquitectura: x86-64.
- Arranque: UEFI + Limine.
- Kernel: monolítico, inicialmente sin multitarea.
- Usuario: uno. No habrá permisos Unix ni cuentas `root`/usuario en la primera versión.
- Consola: CLI propia sobre framebuffer.
- Sistema de archivos de datos: formato propio provisionalmente llamado **AutarsysFS (AFS)**.
- Partición de arranque UEFI: FAT32, solo para que el firmware/bootloader localice los ficheros de arranque.
- Almacenamiento: únicamente el volumen dedicado a Autarsys; no se montarán unidades externas de propósito general.
- Cifrado: previsto como una capa separada del formato AFS. No se considerará que un formato desconocido sea cifrado.

## Desarrollo en Windows 10

La ruta recomendada es Windows 10 + WSL 2 + Ubuntu. Comprueba la versión con `winver`. Para `wsl --install`, Microsoft indica Windows 10 versión 2004 / build 19041 o posterior. WSLg, necesario para mostrar la ventana gráfica de QEMU desde WSL, requiere Windows 10 build 19044 o posterior y un controlador gráfico compatible.

En PowerShell como administrador:

```powershell
wsl --install -d Ubuntu
```

Reinicia cuando Windows lo solicite y termina la configuración de Ubuntu. Después, abre Ubuntu y ejecuta:

```bash
sudo apt update
sudo apt upgrade -y
```

Instala las dependencias del proyecto:

```bash
./scripts/install-deps-wsl.sh
```

Guarda el repositorio dentro del sistema de archivos de Linux, por ejemplo `~/src/autarsys`, en vez de `/mnt/c/...`.

## Compilar y ejecutar

Compilar el kernel:

```bash
make kernel
```

Crear la ISO:

```bash
make iso
```

Ejecutar con firmware UEFI en QEMU:

```bash
make run-uefi
```

Si QEMU no encuentra OVMF, indica la ruta al firmware:

```bash
make run-uefi OVMF_CODE=/usr/share/OVMF/OVMF_CODE_4M.fd
```

La primera construcción descarga Limine v12.9.6 desde su distribución oficial. Se necesita conexión a Internet para esa descarga.

## Estructura del proyecto

```text
boot/                 Configuración de Limine
include/autarsys/     Interfaces internas del kernel
kernel/
  arch/x86_64/         Código específico de arquitectura
  boot/                Solicitudes al bootloader
  console/             Framebuffer, fuente bitmap y terminal
  lib/                 Rutinas básicas de C
  memory/              Próximo módulo: memoria física/virtual/heap
drivers/
  keyboard/             Controlador PS/2 e inicialización de teclado
  storage/              Próximos drivers de disco
  usb/                  Próximo módulo: USB host/HID/Mass Storage
  audio/                Futuro módulo: audio
system/
  shell/                Próximo módulo: intérprete de comandos
  filesystem/           Diseño de AFS y VFS
external/               Dependencias externas integradas o evaluadas
resources/              Fuentes, logo y muestras de audio
docs/                   Arquitectura, almacenamiento, seguridad y roadmap
scripts/                Herramientas para el entorno de desarrollo
```

## Seguridad y límites

- No escribas la ISO sobre el disco interno ni uses herramientas de particionado sobre discos físicos durante esta fase.
- Prueba primero con imágenes de disco en QEMU.
- La partición AFS y el cifrado aún no existen en el código.
- El cifrado se incorporará después de tener lectura/escritura fiable y recuperación ante cortes de alimentación.
- El login no sustituye al cifrado del volumen. Sin aislamiento de procesos ni separación de privilegios, la contraseña de sesión es principalmente una barrera de acceso a la interfaz.

Consulta `docs/ARCHITECTURE.md`, `docs/STORAGE_DESIGN.md`, `docs/SECURITY_MODEL.md`, `docs/WINDOWS_DEVELOPMENT.md` y `docs/ROADMAP.md` antes de implementar nuevos módulos.
