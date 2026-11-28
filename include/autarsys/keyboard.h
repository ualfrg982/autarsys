#ifndef AUTARSYS_KEYBOARD_H
#define AUTARSYS_KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>

#define KEYBOARD_SCANCODE_QUEUE_CAPACITY 128u

void keyboard_init(void);
bool keyboard_try_pop_scancode(uint8_t *scancode);
uint32_t keyboard_scancode_overflow_count(void);
void keyboard_irq1_handler(void);

#endif
