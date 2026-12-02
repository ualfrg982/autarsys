#ifndef AUTARSYS_TERMINAL_H
#define AUTARSYS_TERMINAL_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <autarsys/graphics.h>

#ifndef AUTARSYS_TERMINAL_INPUT_CAPACITY
#define AUTARSYS_TERMINAL_INPUT_CAPACITY 256u
#endif

int terminal_init(void);
void terminal_clear(void);
void terminal_set_foreground(autarsys_color_t color);
void terminal_put_char(uint8_t code);
void terminal_write_codes(const uint8_t *codes, size_t length);
void terminal_write(const char *text);
void terminal_write_line(const char *text);
void terminal_write_system(const char *text);
void terminal_write_system_line(const char *text);
void terminal_write_console(const char *text);
void terminal_write_console_line(const char *text);
void terminal_write_console_codepoints_line(const uint32_t *codepoints,
                                           size_t length);
void terminal_write_console_codes_line(const uint8_t *codes, size_t length);
void terminal_begin_input(void);
bool terminal_input_character(uint32_t codepoint);
/* Adds a logical LF to pending input without submitting the line. */
void terminal_input_line_break(void);
/* Copy and commit the current line without displaying the next input marker. */
bool terminal_input_submit(uint32_t *destination, size_t capacity, size_t *length);
/* Commit the current line without copying it or starting another input line. */
void terminal_input_enter(void);
void terminal_input_backspace(void);

#endif
