#ifndef AUTARSYS_REBOOT_H
#define AUTARSYS_REBOOT_H

/* Request a machine reset. The implementation never returns. */
__attribute__((noreturn)) void system_reboot(void);

#endif
