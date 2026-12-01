#include <autarsys/scancode_set1.h>

enum decoder_state {
    DECODER_NORMAL,
    DECODER_E0,
    DECODER_PAUSE,
    DECODER_PRINT_MAKE_E0,
    DECODER_PRINT_MAKE_CODE,
    DECODER_PRINT_BREAK_E0,
    DECODER_PRINT_BREAK_CODE
};

static enum decoder_state state;
static uint8_t pause_position;

static const uint8_t pause_sequence[] = {0x1Du, 0x45u, 0xE1u, 0x9Du, 0xC5u};

static autarsys_keycode_t normal_key(uint8_t code) {
    switch (code) {
        case 0x02: return KEY_DIGIT_1;
        case 0x03: return KEY_DIGIT_2;
        case 0x04: return KEY_DIGIT_3;
        case 0x05: return KEY_DIGIT_4;
        case 0x06: return KEY_DIGIT_5;
        case 0x07: return KEY_DIGIT_6;
        case 0x08: return KEY_DIGIT_7;
        case 0x09: return KEY_DIGIT_8;
        case 0x0A: return KEY_DIGIT_9;
        case 0x0B: return KEY_DIGIT_0;
        case 0x0C: return KEY_MINUS_POSITION;
        case 0x0D: return KEY_EQUAL_POSITION;
        case 0x0E: return KEY_BACKSPACE;
        case 0x0F: return KEY_TAB;
        case 0x10: return KEY_Q;
        case 0x11: return KEY_W;
        case 0x12: return KEY_E;
        case 0x13: return KEY_R;
        case 0x14: return KEY_T;
        case 0x15: return KEY_Y;
        case 0x16: return KEY_U;
        case 0x17: return KEY_I;
        case 0x18: return KEY_O;
        case 0x19: return KEY_P;
        case 0x1A: return KEY_LEFT_BRACKET_POSITION;
        case 0x1B: return KEY_RIGHT_BRACKET_POSITION;
        case 0x1C: return KEY_ENTER;
        case 0x1D: return KEY_LEFT_CTRL;
        case 0x1E: return KEY_A;
        case 0x1F: return KEY_S;
        case 0x20: return KEY_D;
        case 0x21: return KEY_F;
        case 0x22: return KEY_G;
        case 0x23: return KEY_H;
        case 0x24: return KEY_J;
        case 0x25: return KEY_K;
        case 0x26: return KEY_L;
        case 0x27: return KEY_SEMICOLON_POSITION;
        case 0x28: return KEY_APOSTROPHE_POSITION;
        case 0x29: return KEY_GRAVE_POSITION;
        case 0x2A: return KEY_LEFT_SHIFT;
        case 0x2B: return KEY_BACKSLASH_POSITION;
        case 0x2C: return KEY_Z;
        case 0x2D: return KEY_X;
        case 0x2E: return KEY_C;
        case 0x2F: return KEY_V;
        case 0x30: return KEY_B;
        case 0x31: return KEY_N;
        case 0x32: return KEY_M;
        case 0x33: return KEY_COMMA_POSITION;
        case 0x34: return KEY_PERIOD_POSITION;
        case 0x35: return KEY_SLASH_POSITION;
        case 0x56: return KEY_ISO_EXTRA_POSITION;
        case 0x36: return KEY_RIGHT_SHIFT;
        case 0x38: return KEY_LEFT_ALT;
        case 0x39: return KEY_SPACE;
        case 0x3A: return KEY_CAPS_LOCK;
        case 0x01: return KEY_ESCAPE;
        default: return KEY_NONE;
    }
}

static autarsys_keycode_t extended_key(uint8_t code) {
    switch (code) {
        case 0x1C: return KEY_KEYPAD_ENTER;
        case 0x1D: return KEY_RIGHT_CTRL;
        case 0x35: return KEY_KEYPAD_SLASH;
        case 0x38: return KEY_RIGHT_ALT;
        case 0x47: return KEY_HOME;
        case 0x48: return KEY_UP;
        case 0x49: return KEY_PAGE_UP;
        case 0x4B: return KEY_LEFT;
        case 0x4D: return KEY_RIGHT;
        case 0x4F: return KEY_END;
        case 0x50: return KEY_DOWN;
        case 0x51: return KEY_PAGE_DOWN;
        case 0x52: return KEY_INSERT;
        case 0x53: return KEY_DELETE;
        case 0x5B: return KEY_LEFT_GUI;
        case 0x5C: return KEY_RIGHT_GUI;
        case 0x5D: return KEY_MENU;
        default: return KEY_NONE;
    }
}

static bool emit(autarsys_keycode_t key, uint8_t code,
                 autarsys_key_transition_t *transition) {
    if (key == KEY_NONE) return false;
    transition->key = key;
    transition->pressed = (uint8_t)((code & 0x80u) == 0);
    return true;
}

void scancode_set1_init(void) {
    state = DECODER_NORMAL;
    pause_position = 0;
}

bool scancode_set1_feed(uint8_t byte, autarsys_key_transition_t *transition) {
    if (transition == 0) return false;

    for (;;) {
        switch (state) {
            case DECODER_PAUSE:
                if (byte == pause_sequence[pause_position]) {
                    ++pause_position;
                    if (pause_position == sizeof(pause_sequence)) {
                        state = DECODER_NORMAL;
                        pause_position = 0;
                    }
                    return false;
                }
                state = DECODER_NORMAL;
                pause_position = 0;
                continue; /* A malformed/incomplete prefix must not eat this byte. */

            case DECODER_PRINT_MAKE_E0:
                if (byte == 0xE0u) {
                    state = DECODER_PRINT_MAKE_CODE;
                    return false;
                }
                state = DECODER_NORMAL;
                continue;

            case DECODER_PRINT_MAKE_CODE:
                state = DECODER_NORMAL;
                if (byte == 0x37u) return emit(KEY_PRINT_SCREEN, byte, transition);
                continue;

            case DECODER_PRINT_BREAK_E0:
                if (byte == 0xE0u) {
                    state = DECODER_PRINT_BREAK_CODE;
                    return false;
                }
                state = DECODER_NORMAL;
                continue;

            case DECODER_PRINT_BREAK_CODE:
                state = DECODER_NORMAL;
                if (byte == 0xAAu) {
                    transition->key = KEY_PRINT_SCREEN;
                    transition->pressed = 0;
                    return true;
                }
                continue;

            case DECODER_E0: {
                state = DECODER_NORMAL;
                if (byte == 0xE0u) continue;
                if (byte == 0xE1u) {
                    state = DECODER_PAUSE;
                    pause_position = 0;
                    return false;
                }
                if (byte == 0x2Au) {
                    state = DECODER_PRINT_MAKE_E0;
                    return false;
                }
                if (byte == 0xB7u) {
                    state = DECODER_PRINT_BREAK_E0;
                    return false;
                }
                if (byte == 0xAAu) return false; /* Print Screen fake Shift break. */
                const uint8_t code = (uint8_t)(byte & 0x7Fu);
                const autarsys_keycode_t key = extended_key(code);
                if (key != KEY_NONE) return emit(key, byte, transition);
                /* Unknown E0 sequence: retry as an ordinary byte. */
                byte = code;
                continue;
            }

            case DECODER_NORMAL:
            default:
                if (byte == 0xE0u) {
                    state = DECODER_E0;
                    return false;
                }
                if (byte == 0xE1u) {
                    state = DECODER_PAUSE;
                    pause_position = 0;
                    return false;
                }
                return emit(normal_key((uint8_t)(byte & 0x7Fu)), byte, transition);
        }
    }
}
