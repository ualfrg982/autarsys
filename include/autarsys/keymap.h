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
    bool alt;   /* Left Alt state, kept distinct from AltGr. */
    bool altgr; /* Right Alt (E0 38) state, kept distinct from Alt. */
} autarsys_key_modifiers_t;

typedef enum autarsys_dead_key {
    AUTARSYS_DEAD_KEY_NONE,
    AUTARSYS_DEAD_KEY_ACUTE,
    AUTARSYS_DEAD_KEY_DIAERESIS
} autarsys_dead_key_t;

typedef enum autarsys_key_event_type {
    AUTARSYS_KEY_EVENT_CHARACTER,
    AUTARSYS_KEY_EVENT_ENTER,
    AUTARSYS_KEY_EVENT_BACKSPACE,
    AUTARSYS_KEY_EVENT_ESCAPE,
    AUTARSYS_KEY_EVENT_LINE_BREAK,
    /* Internal translation result; keyboard_try_get_event consumes it. */
    AUTARSYS_KEY_EVENT_DEAD_KEY
} autarsys_key_event_type_t;

typedef struct autarsys_key_event {
    autarsys_key_event_type_t type;
    uint32_t codepoint;
    autarsys_dead_key_t dead_key;
} autarsys_key_event_t;

bool autarsys_keymap_translate(autarsys_keyboard_layout_t layout,
                               autarsys_keycode_t key,
                               const autarsys_key_modifiers_t *modifiers,
                               autarsys_key_event_t *event);

#endif
