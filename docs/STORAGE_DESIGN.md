# Diseño de almacenamiento de Autarsys

## 1. Particionado previsto

Para un disco dedicado a Autarsys se propone una tabla GPT con:

| Partición | Formato | Uso |
|---|---|---|
| EFI System Partition (ESP) | FAT32 | `EFI/BOOT/BOOTX64.EFI`, configuración de Limine y kernel |
| Autarsys Volume | AFS | Sistema, configuración y datos del usuario; cifrado en una fase posterior |

FAT32 se mantiene solo en la ESP por compatibilidad con el arranque UEFI. No será el sistema de archivos principal.

No se debe particionar el SSD del usuario ni grabar imágenes en dispositivos físicos durante el desarrollo inicial. Todas las pruebas de lectura/escritura se harán primero sobre imágenes de disco de QEMU.

## 2. Capa de bloques

Definir una interfaz independiente del dispositivo:

```c
struct block_device {
    uint64_t block_count;
    uint32_t logical_block_size;
    int (*read_blocks)(struct block_device *, uint64_t lba,
                       uint32_t count, void *buffer);
    int (*write_blocks)(struct block_device *, uint64_t lba,
                        uint32_t count, const void *buffer);
    int (*flush)(struct block_device *);
};
```

La primera implementación será un dispositivo virtual de QEMU. Más adelante se añadirán controladores para el hardware real que se decida soportar (por ejemplo, NVMe o AHCI para el SSD, y xHCI + USB Mass Storage para el USB).

## 3. AutarsysFS (AFS) — propuesta inicial

AFS es un formato propio. La versión inicial puede usar bloques lógicos de 4096 bytes e incluir:

- Dos copias del superblock con número de generación y checksum.
- Bitmap de asignación de bloques.
- Tabla de nodos (metadatos de archivos y directorios).
- Entradas de directorio (nombre -> identificador de nodo).
- Extents o listas de bloques para los datos de cada archivo.
- Registro de transacciones o mecanismo copy-on-write para recuperar metadatos tras una interrupción.
- Identificador de volumen y versión del formato.

Los permisos de propietario/grupo/otros no son necesarios para el modelo de un usuario. Sí se necesitan metadatos internos para distinguir archivos y directorios, registrar tamaños, localizar bloques y validar el estado del volumen.

## 4. Orden de implementación

1. Crear una imagen de disco en el host y un driver de bloques virtual para QEMU.
2. Leer una imagen AFS de prueba en modo solo lectura.
3. Implementar `stat`, listar directorios y leer archivos.
4. Implementar bitmap, creación y borrado de nodos.
5. Implementar escritura y ampliación de archivos.
6. Añadir comprobación de consistencia y recuperación tras apagado abrupto.
7. Añadir la capa de cifrado.
8. Integrar dispositivos físicos: primero el dispositivo que se vaya a soportar en el portátil y, después, almacenamiento USB persistente.

## 5. Live USB sin driver USB inicial

El firmware UEFI puede leer la ESP y Limine puede cargar el kernel antes de que Autarsys tenga un driver USB propio. Para las primeras pruebas Live, el bootloader puede cargar una imagen AFS como módulo en RAM. Así Autarsys podrá probar AFS en modo solo lectura o con cambios temporales sin controlar todavía el USB desde el kernel.

Eso no proporciona persistencia. Para guardar cambios en el propio USB después de arrancar habrá que implementar el controlador host USB (normalmente xHCI en hardware actual), USB Mass Storage y el protocolo de comandos del dispositivo. Esta será una fase posterior.

## 6. Cifrado: separado del formato

Un formato de archivos desconocido no cifra los datos. El diseño previsto es:

`VFS -> AFS -> capa de cifrado autenticado -> driver de bloques -> dispositivo`

Así se cifran tanto el contenido como los metadatos de AFS. La ESP de arranque seguirá siendo legible para UEFI y contendrá el bootloader y el kernel.

La implementación requiere una biblioteca criptográfica externa auditada, un generador de números aleatorios fiable, derivación de clave desde contraseña y gestión estricta de nonces. No se implementarán algoritmos criptográficos propios.
