#ifndef AUTARSYS_SYSTEM_BANNER_H
#define AUTARSYS_SYSTEM_BANNER_H

#include <stddef.h>

/* Emit the same startup banner with the appropriate terminal origin marker. */
size_t system_banner_line_count(void);
const char *system_banner_line(size_t index);
void system_banner_write_system(void);
void system_banner_write_console(void);

#endif
