#ifndef AUTARSYS_KEYBOARD_H
#define AUTARSYS_KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>
#include <autarsys/keymap.h>

#define KEYBOARD_SCANCODE_QUEUE_CAPACITY 128u

void keyboard_init(void);
bool keyboard_try_pop_scancode(uint8_t *scancode);
uint32_t keyboard_scancode_overflow_count(void);
/* Normal-context consumer API; do not consume the raw queue concurrently. */
bool keyboard_try_get_event(autarsys_key_event_t *event);
/* Discards queued key events in normal context while updating modifier state. */
void keyboard_discard_pending_events(void);
void keyboard_irq1_handler(void);

#endif
