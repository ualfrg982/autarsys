#include <autarsys/keymap.h>

struct key_mapping {
    uint32_t normal;
    uint32_t shifted;
    bool letter_case;
};

static const struct key_mapping us_map[KEYCODE_COUNT] = {
    [KEY_DIGIT_1] = {'1', '!'}, [KEY_DIGIT_2] = {'2', '@'},
    [KEY_DIGIT_3] = {'3', '#'}, [KEY_DIGIT_4] = {'4', '$'},
    [KEY_DIGIT_5] = {'5', '%'}, [KEY_DIGIT_6] = {'6', '^'},
    [KEY_DIGIT_7] = {'7', '&'}, [KEY_DIGIT_8] = {'8', '*'},
    [KEY_DIGIT_9] = {'9', '('}, [KEY_DIGIT_0] = {'0', ')'},
    [KEY_MINUS_POSITION] = {'-', '_'}, [KEY_EQUAL_POSITION] = {'=', '+'},
    [KEY_LEFT_BRACKET_POSITION] = {'[', '{'},
    [KEY_RIGHT_BRACKET_POSITION] = {']', '}'},
    [KEY_BACKSLASH_POSITION] = {'\\', '|'},
    [KEY_SEMICOLON_POSITION] = {';', ':'},
    [KEY_APOSTROPHE_POSITION] = {'\'', '"'},
    [KEY_COMMA_POSITION] = {',', '<'},
    [KEY_PERIOD_POSITION] = {'.', '>'},
    [KEY_SLASH_POSITION] = {'/', '?'},
    [KEY_SPACE] = {' ', ' '}
};

static const struct key_mapping es_map[KEYCODE_COUNT] = {
    [KEY_DIGIT_1] = {'1', '!'}, [KEY_DIGIT_2] = {'2', '"'},
    [KEY_DIGIT_3] = {'3', 0}, [KEY_DIGIT_4] = {'4', '$'},
    [KEY_DIGIT_5] = {'5', '%'},
    [KEY_DIGIT_6] = {'6', '&'}, [KEY_DIGIT_7] = {'7', '/'},
    [KEY_DIGIT_8] = {'8', '('}, [KEY_DIGIT_9] = {'9', ')'},
    [KEY_DIGIT_0] = {'0', '='},
    [KEY_MINUS_POSITION] = {'\'', '?'},
    [KEY_EQUAL_POSITION] = {0x00A1u, 0x00BFu},
    [KEY_RIGHT_BRACKET_POSITION] = {'+', '*'},
    [KEY_BACKSLASH_POSITION] = {0x00E7u, 0x00C7u, true},
    [KEY_SEMICOLON_POSITION] = {0x00F1u, 0x00D1u, true},
    [KEY_COMMA_POSITION] = {',', ';'},
    [KEY_PERIOD_POSITION] = {'.', ':'},
    [KEY_SLASH_POSITION] = {'-', '_'},
    [KEY_SPACE] = {' ', ' '}
};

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

    if (modifiers->ctrl || modifiers->alt) return false;

    if (key == KEY_ENTER) {
        event->type = AUTARSYS_KEY_EVENT_ENTER;
        event->codepoint = 0;
        return true;
    }
    if (key == KEY_BACKSPACE) {
        event->type = AUTARSYS_KEY_EVENT_BACKSPACE;
        event->codepoint = 0;
        return true;
    }

    uint32_t codepoint;
    const struct key_mapping *map =
        layout == AUTARSYS_KEYBOARD_LAYOUT_ES ? es_map : us_map;
    const struct key_mapping mapping = map[key];
    if (is_letter(key) || mapping.letter_case) {
        const bool uppercase = modifiers->shift != modifiers->caps_lock;
        if (is_letter(key)) {
            codepoint = letter_codepoint(key, uppercase);
        } else {
            codepoint = uppercase ? mapping.shifted : mapping.normal;
        }
    } else {
        codepoint = modifiers->shift ? mapping.shifted : mapping.normal;
    }

    if (codepoint == 0) return false;
    event->type = AUTARSYS_KEY_EVENT_CHARACTER;
    event->codepoint = codepoint;
    return true;
}
