#include <autarsys/keymap.h>

struct key_mapping {
    uint32_t level[4]; /* base, Shift, Alt, Shift+Alt */
    bool letter_case;
    bool altgr_letter_case;
    autarsys_dead_key_t dead[4];
};

#define MAP4(base, shift, altgr, shift_altgr) \
    {{base, shift, altgr, shift_altgr}, false, false, {0, 0, 0, 0}}
#define LETTER4(base, shift, altgr, shift_altgr) \
    {{base, shift, altgr, shift_altgr}, true, false, {0, 0, 0, 0}}
#define ALTLETTER4(base, shift, altgr, shift_altgr) \
    {{base, shift, altgr, shift_altgr}, true, true, {0, 0, 0, 0}}
#define DEAD4(normal, shifted, altgr, shift_altgr) \
    {{0, 0, altgr, shift_altgr}, false, false, {normal, shifted, 0, 0}}

static const struct key_mapping us_map[KEYCODE_COUNT] = {
    [KEY_DIGIT_1] = MAP4('1', '!', '|', 0),
    [KEY_DIGIT_2] = MAP4('2', '@', 0, 0),
    [KEY_DIGIT_3] = MAP4('3', '#', 0, 0),
    [KEY_DIGIT_4] = MAP4('4', '$', 0, 0),
    [KEY_DIGIT_5] = MAP4('5', '%', 0x20ACu, 0x00A2u),
    [KEY_DIGIT_6] = MAP4('6', '^', 0x00ACu, 0),
    [KEY_DIGIT_7] = MAP4('7', '&', 0, 0),
    [KEY_DIGIT_8] = MAP4('8', '*', 0, 0),
    [KEY_DIGIT_9] = MAP4('9', '(', 0, 0),
    [KEY_DIGIT_0] = MAP4('0', ')', 0, 0),
    [KEY_MINUS_POSITION] = MAP4('-', '_', 0, 0),
    [KEY_EQUAL_POSITION] = MAP4('=', '+', 0, 0),
    [KEY_LEFT_BRACKET_POSITION] = MAP4('[', '{', 0, 0),
    [KEY_RIGHT_BRACKET_POSITION] = MAP4(']', '}', 0, 0),
    [KEY_BACKSLASH_POSITION] = MAP4('\\', '|', 0, 0),
    [KEY_SEMICOLON_POSITION] = MAP4(';', ':', 0, 0),
    [KEY_APOSTROPHE_POSITION] = MAP4('\'', '"', 0, 0),
    [KEY_GRAVE_POSITION] = DEAD4(AUTARSYS_DEAD_KEY_ACUTE,
                                 AUTARSYS_DEAD_KEY_DIAERESIS, 0, 0),
    [KEY_COMMA_POSITION] = MAP4(',', '<', 0, 0),
    [KEY_PERIOD_POSITION] = MAP4('.', '>', 0, 0),
    [KEY_SLASH_POSITION] = MAP4('/', '?', 0, 0),
    [KEY_SPACE] = MAP4(' ', ' ', ' ', ' '),
    [KEY_N] = ALTLETTER4('n', 'N', 0x00F1u, 0x00D1u),
    [KEY_C] = ALTLETTER4('c', 'C', 0x00E7u, 0x00C7u),
    [KEY_E] = LETTER4('e', 'E', 0x20ACu, 0),
    [KEY_X] = LETTER4('x', 'X', 0x00D7u, 0),
    [KEY_O] = LETTER4('o', 'O', 0x00B0u, 0)
};

static const struct key_mapping es_map[KEYCODE_COUNT] = {
    [KEY_DIGIT_1] = MAP4('1', '!', '|', 0),
    [KEY_DIGIT_2] = MAP4('2', '"', '@', 0),
    [KEY_DIGIT_3] = MAP4('3', 0x2665u, '#', 0),
    [KEY_DIGIT_4] = MAP4('4', '$', 0x263Bu, 0x00D7u),
    [KEY_DIGIT_5] = MAP4('5', '%', 0x20ACu, 0x00A2u),
    [KEY_DIGIT_6] = MAP4('6', '&', 0x00ACu, 0),
    [KEY_DIGIT_7] = MAP4('7', '/', 0x00D7u, 0),
    [KEY_DIGIT_8] = MAP4('8', '(', 0x2592u, 0),
    [KEY_DIGIT_9] = MAP4('9', ')', 0x2588u, 0),
    [KEY_DIGIT_0] = MAP4('0', '=', 0x25A1u, 0),
    [KEY_MINUS_POSITION] = MAP4('\'', '?', 0, 0),
    [KEY_EQUAL_POSITION] = MAP4(0x00A1u, 0x00BFu, 0, 0),
    [KEY_LEFT_BRACKET_POSITION] = MAP4(0, '^', '[', '{'),
    [KEY_RIGHT_BRACKET_POSITION] = MAP4('+', '*', ']', '}'),
    [KEY_BACKSLASH_POSITION] = LETTER4(0x00E7u, 0x00C7u, '}', '|'),
    [KEY_ISO_EXTRA_POSITION] = MAP4('<', '>', 0, 0),
    [KEY_SEMICOLON_POSITION] = LETTER4(0x00F1u, 0x00D1u, 0, 0),
    [KEY_APOSTROPHE_POSITION] = DEAD4(AUTARSYS_DEAD_KEY_ACUTE,
                                      AUTARSYS_DEAD_KEY_DIAERESIS, '{', 0),
    [KEY_GRAVE_POSITION] = MAP4(0x00B0u, '^', '\\', 0),
    [KEY_COMMA_POSITION] = MAP4(',', ';', 0, 0),
    [KEY_PERIOD_POSITION] = MAP4('.', ':', 0, 0),
    [KEY_SLASH_POSITION] = MAP4('-', '_', 0, 0),
    [KEY_SPACE] = MAP4(' ', ' ', ' ', ' ')
};

#undef MAP4
#undef LETTER4
#undef ALTLETTER4
#undef DEAD4

static bool is_letter(autarsys_keycode_t key) {
    return key >= KEY_A && key <= KEY_Z;
}

static uint32_t letter_codepoint(autarsys_keycode_t key, bool uppercase) {
    const uint32_t offset = (uint32_t)(key - KEY_A);
    return (uppercase ? (uint32_t)'A' : (uint32_t)'a') + offset;
}

bool autarsys_keymap_translate(autarsys_keyboard_layout_t layout,
                               autarsys_keycode_t key,
                               const autarsys_key_modifiers_t *modifiers,
                               autarsys_key_event_t *event) {
    if (modifiers == 0 || event == 0 ||
        (layout != AUTARSYS_KEYBOARD_LAYOUT_ES &&
         layout != AUTARSYS_KEYBOARD_LAYOUT_US) ||
        key <= KEY_NONE || key >= KEYCODE_COUNT) return false;

    if (key == KEY_ESCAPE) {
        event->type = AUTARSYS_KEY_EVENT_ESCAPE;
        event->codepoint = 0;
        event->dead_key = AUTARSYS_DEAD_KEY_NONE;
        return true;
    }

    /* Ctrl has no writing map. Left Alt and AltGr share the alternate map. */
    if (modifiers->ctrl) return false;

    if (key == KEY_SPACE && modifiers->shift &&
        !modifiers->alt && !modifiers->altgr) {
        event->type = AUTARSYS_KEY_EVENT_LINE_BREAK;
        event->codepoint = 0;
        event->dead_key = AUTARSYS_DEAD_KEY_NONE;
        return true;
    }

    if (key == KEY_ENTER) {
        event->type = AUTARSYS_KEY_EVENT_ENTER;
        event->codepoint = 0;
        event->dead_key = AUTARSYS_DEAD_KEY_NONE;
        return true;
    }
    if (key == KEY_BACKSPACE) {
        event->type = AUTARSYS_KEY_EVENT_BACKSPACE;
        event->codepoint = 0;
        event->dead_key = AUTARSYS_DEAD_KEY_NONE;
        return true;
    }
    const struct key_mapping *map =
        layout == AUTARSYS_KEYBOARD_LAYOUT_ES ? es_map : us_map;
    const struct key_mapping mapping = map[key];
    const bool alt_layer = modifiers->alt || modifiers->altgr;
    const unsigned level = alt_layer
        ? (modifiers->shift ? 3u : 2u)
        : (modifiers->shift ? 1u : 0u);

    if (mapping.dead[level] != AUTARSYS_DEAD_KEY_NONE) {
        event->type = AUTARSYS_KEY_EVENT_DEAD_KEY;
        event->codepoint = 0;
        event->dead_key = mapping.dead[level];
        return true;
    }

    uint32_t codepoint;
    if (is_letter(key)) {
        const bool uppercase = modifiers->shift != modifiers->caps_lock;
        if (alt_layer) {
            if (mapping.altgr_letter_case)
                codepoint = mapping.level[uppercase ? 3u : 2u];
            else
                codepoint = mapping.level[modifiers->shift ? 3u : 2u];
        } else {
            codepoint = letter_codepoint(key, uppercase);
        }
    } else if (mapping.letter_case) {
        const bool uppercase = modifiers->shift != modifiers->caps_lock;
        const unsigned letter_level = alt_layer
            ? (modifiers->shift ? 3u : 2u)
            : (uppercase ? 1u : 0u);
        codepoint = mapping.level[letter_level];
    } else {
        codepoint = mapping.level[level];
    }

    if (codepoint == 0) return false;
    event->type = AUTARSYS_KEY_EVENT_CHARACTER;
    event->codepoint = codepoint;
    event->dead_key = AUTARSYS_DEAD_KEY_NONE;
    return true;
}
