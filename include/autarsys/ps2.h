#ifndef AUTARSYS_PS2_H
#define AUTARSYS_PS2_H

#include <stdint.h>

/* Configure the first i8042 port for IRQ1 and translated Set 1 bytes. */
int ps2_keyboard_init(void);
int ps2_keyboard_read_scancode(uint8_t *scancode);

#endif
