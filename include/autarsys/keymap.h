#ifndef AUTARSYS_KEYMAP_H
#define AUTARSYS_KEYMAP_H

#include <stdbool.h>
#include <stdint.h>
#include <autarsys/keycodes.h>

typedef enum autarsys_keyboard_layout {
    AUTARSYS_KEYBOARD_LAYOUT_ES = 0,
    AUTARSYS_KEYBOARD_LAYOUT_US = 1
} autarsys_keyboard_layout_t;

typedef struct autarsys_key_modifiers {
    bool shift;
    bool caps_lock;
    bool ctrl;
    bool alt;
} autarsys_key_modifiers_t;

typedef enum autarsys_key_event_type {
    AUTARSYS_KEY_EVENT_CHARACTER,
    AUTARSYS_KEY_EVENT_ENTER,
    AUTARSYS_KEY_EVENT_BACKSPACE
} autarsys_key_event_type_t;

typedef struct autarsys_key_event {
    autarsys_key_event_type_t type;
    uint32_t codepoint;
} autarsys_key_event_t;

bool autarsys_keymap_translate(autarsys_keyboard_layout_t layout,
                               autarsys_keycode_t key,
                               const autarsys_key_modifiers_t *modifiers,
                               autarsys_key_event_t *event);

#endif
