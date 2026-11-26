# Modelo de usuario y seguridad

## Modelo inicial

- Una única cuenta local.
- Sin permisos POSIX, UID/GID ni grupos.
- Sin procesos de usuario aislados en la primera versión.
- Shell y comandos ejecutados dentro del entorno privilegiado del kernel.
- Compilaciones de desarrollo con `DEBUG`, salida serie y herramientas de diagnóstico.
- Un modo de recuperación podrá ofrecer comprobación del volumen, copia/restauración y restablecimiento, sin convertirse en una segunda cuenta permanente.

Un segundo usuario llamado `root` no aporta aislamiento real mientras solo exista un kernel monolítico y una shell privilegiada. Se reconsiderará si Autarsys incorpora procesos aislados o separación entre modo usuario y modo kernel.

## Contraseña y cifrado

La contraseña no debe guardarse en texto plano. La autenticación para desbloquear el volumen utilizará una KDF de contraseña (por ejemplo Argon2id) y una sal aleatoria. La clave derivada desbloqueará una clave de volumen o derivará claves separadas para cifrado y autenticación.

La biblioteca Monocypher es candidata para evaluación: su documentación describe AEAD, Argon2 y derivación de claves. Antes de integrarla se revisarán la versión, licencia, APIs, requisitos de memoria, fuente de aleatoriedad y adaptación a un entorno freestanding.

## Límites de seguridad

- El formato AFS no es una medida de seguridad por sí solo.
- Un login sin cifrado no impide leer el disco conectándolo a otro equipo.
- El cifrado de volumen protege principalmente datos apagados/en reposo; la clave debe estar en RAM mientras el volumen está desbloqueado.
- La ESP y el kernel de arranque quedan fuera del volumen cifrado inicial. Proteger la cadena de arranque frente a manipulación requeriría Secure Boot y gestión de claves de firmware, una fase posterior.
- El sistema inicial no pretende defenderse de firmware comprometido, ataques físicos avanzados o código malicioso ejecutado con privilegios de kernel.

No se considerará el cifrado listo para datos reales hasta probar recuperación ante cortes de alimentación, integridad de bloques, rotación/recuperación de claves y destrucción de secretos temporales.
