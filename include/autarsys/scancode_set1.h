#ifndef AUTARSYS_SCANCODE_SET1_H
#define AUTARSYS_SCANCODE_SET1_H

#include <stdbool.h>
#include <stdint.h>
#include <autarsys/keycodes.h>

void scancode_set1_init(void);
bool scancode_set1_feed(uint8_t byte, autarsys_key_transition_t *transition);

#endif
