#ifndef AUTARSYS_TERMINAL_H
#define AUTARSYS_TERMINAL_H

#include <stddef.h>
#include <stdint.h>
#include <autarsys/graphics.h>

int terminal_init(void);
void terminal_clear(void);
void terminal_set_foreground(autarsys_color_t color);
void terminal_put_char(uint8_t code);
void terminal_write_codes(const uint8_t *codes, size_t length);
void terminal_write(const char *text);
void terminal_write_line(const char *text);

#endif
