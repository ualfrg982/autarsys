#ifndef AUTARSYS_TERMINAL_H
#define AUTARSYS_TERMINAL_H

#include <stdint.h>

#define COLOR_BLACK  0x101318u
#define COLOR_WHITE  0xe8edf2u
#define COLOR_GREEN  0x72e0a2u
#define COLOR_CYAN   0x73d9e6u
#define COLOR_GREY   0x84909du
#define COLOR_AMBER  0xf0c674u

int terminal_init(void);
void terminal_clear(uint32_t background);
void terminal_set_colors(uint32_t foreground, uint32_t background);
void terminal_write(const char *text);
void terminal_write_line(const char *text);

#endif
