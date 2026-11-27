#include <autarsys/charset.h>
#include <autarsys/font.h>

static uint8_t replacement_code(void) {
    return AUTARSYS_CHAR_QUESTION;
}

uint8_t autarsys_code_from_unicode(uint32_t codepoint) {
    if (codepoint >= 'A' && codepoint <= 'Z') {
        return (uint8_t)(AUTARSYS_CHAR_A + (codepoint - 'A') * 2u);
    }
    if (codepoint >= 'a' && codepoint <= 'z') {
        return (uint8_t)(AUTARSYS_CHAR_LOWER_A + (codepoint - 'a') * 2u);
    }
    if (codepoint >= '1' && codepoint <= '8') {
        return (uint8_t)(AUTARSYS_CHAR_DIGIT_1 + (codepoint - '1'));
    }

    switch (codepoint) {
        case 0x0000: return AUTARSYS_CHAR_NUL;
        case 0x0008: return AUTARSYS_CHAR_BACKSPACE;
        case 0x0009: return AUTARSYS_CHAR_TAB;
        case 0x000a: return AUTARSYS_CHAR_LF;
        case 0x000d: return AUTARSYS_CHAR_CR;
        case 0x001b: return AUTARSYS_CHAR_ESC;
        case 0x007f: return AUTARSYS_CHAR_DEL;
        case ' ': return AUTARSYS_CHAR_SPACE;
        case '9': return AUTARSYS_CHAR_DIGIT_9;
        case '0': return AUTARSYS_CHAR_DIGIT_0;
        case '.': return AUTARSYS_CHAR_PERIOD;
        case ',': return AUTARSYS_CHAR_COMMA;
        case ':': return AUTARSYS_CHAR_COLON;
        case ';': return AUTARSYS_CHAR_SEMICOLON;
        case '-': return AUTARSYS_CHAR_HYPHEN;
        case '_': return AUTARSYS_CHAR_UNDERSCORE;
        case '<': return AUTARSYS_CHAR_LESS_THAN;
        case '>': return AUTARSYS_CHAR_GREATER_THAN;
        case '(': return AUTARSYS_CHAR_LEFT_PAREN;
        case ')': return AUTARSYS_CHAR_RIGHT_PAREN;
        case '[': return AUTARSYS_CHAR_LEFT_BRACKET;
        case ']': return AUTARSYS_CHAR_RIGHT_BRACKET;
        case '{': return AUTARSYS_CHAR_LEFT_BRACE;
        case '}': return AUTARSYS_CHAR_RIGHT_BRACE;
        case '/': return AUTARSYS_CHAR_SLASH;
        case '\\': return AUTARSYS_CHAR_BACKSLASH;
        case '\'': return AUTARSYS_CHAR_APOSTROPHE;
        case '"': return AUTARSYS_CHAR_QUOTATION_MARK;
        case '*': return AUTARSYS_CHAR_ASTERISK;
        case '+': return AUTARSYS_CHAR_PLUS;
        case '=': return AUTARSYS_CHAR_EQUALS;
        case '^': return AUTARSYS_CHAR_CARET;
        case '$': return AUTARSYS_CHAR_DOLLAR;
        case '&': return AUTARSYS_CHAR_AMPERSAND;
        case '%': return AUTARSYS_CHAR_PERCENT;
        case '@': return AUTARSYS_CHAR_AT;
        case '|': return AUTARSYS_CHAR_VERTICAL_LINE;
        case '#': return AUTARSYS_CHAR_HASH;
        case '!': return AUTARSYS_CHAR_EXCLAMATION;
        case '?': return AUTARSYS_CHAR_QUESTION;
        case 0x00d1: return AUTARSYS_CHAR_NTILDE;
        case 0x00f1: return AUTARSYS_CHAR_LOWER_NTILDE;
        case 0x00c7: return AUTARSYS_CHAR_C_CEDILLA;
        case 0x00e7: return AUTARSYS_CHAR_LOWER_C_CEDILLA;
        case 0x00c1: return AUTARSYS_CHAR_A_ACUTE;
        case 0x00e1: return AUTARSYS_CHAR_LOWER_A_ACUTE;
        case 0x00c9: return AUTARSYS_CHAR_E_ACUTE;
        case 0x00e9: return AUTARSYS_CHAR_LOWER_E_ACUTE;
        case 0x00cd: return AUTARSYS_CHAR_I_ACUTE;
        case 0x00ed: return AUTARSYS_CHAR_LOWER_I_ACUTE;
        case 0x00d3: return AUTARSYS_CHAR_O_ACUTE;
        case 0x00f3: return AUTARSYS_CHAR_LOWER_O_ACUTE;
        case 0x00da: return AUTARSYS_CHAR_U_ACUTE;
        case 0x00fa: return AUTARSYS_CHAR_LOWER_U_ACUTE;
        case 0x00dc: return AUTARSYS_CHAR_U_UMLAUT;
        case 0x00fc: return AUTARSYS_CHAR_LOWER_U_UMLAUT;
        case 0x00a1: return AUTARSYS_CHAR_INVERTED_EXCLAMATION;
        case 0x00bf: return AUTARSYS_CHAR_INVERTED_QUESTION;
        case 0x00d7: return AUTARSYS_CHAR_MULTIPLICATION;
        case 0x00b0: return AUTARSYS_CHAR_DEGREE;
        case 0x20ac: return AUTARSYS_CHAR_EURO;
        case 0x00a2: return AUTARSYS_CHAR_CENT;
        case 0x00ac: return AUTARSYS_CHAR_NOT;
        case 0x2665: return AUTARSYS_CHAR_HEART;
        case 0x263b: return AUTARSYS_CHAR_SMILEY;
        default: return replacement_code();
    }
}

static int is_continuation(uint8_t byte) {
    return (byte & 0xc0u) == 0x80u;
}

static int decode_utf8(const char *text, uint32_t *codepoint, size_t *consumed) {
    const uint8_t *bytes = (const uint8_t *)text;
    const uint8_t first = bytes[0];
    *consumed = 1;

    if (first < 0x80u) {
        *codepoint = first;
        return 1;
    }

    if (first >= 0xc2u && first <= 0xdfu) {
        const uint8_t second = bytes[1];
        if (second == 0 || !is_continuation(second)) return 0;
        *codepoint = ((uint32_t)(first & 0x1fu) << 6) |
                     (uint32_t)(second & 0x3fu);
        *consumed = 2;
        return 1;
    }

    if (first >= 0xe0u && first <= 0xefu) {
        const uint8_t second = bytes[1];
        if (second == 0 || !is_continuation(second)) return 0;
        const uint8_t third = bytes[2];
        if (third == 0 || !is_continuation(third)) return 0;
        const uint32_t value = ((uint32_t)(first & 0x0fu) << 12) |
                               ((uint32_t)(second & 0x3fu) << 6) |
                               (uint32_t)(third & 0x3fu);
        if (value < 0x800u || (value >= 0xd800u && value <= 0xdfffu)) return 0;
        *codepoint = value;
        *consumed = 3;
        return 1;
    }

    if (first >= 0xf0u && first <= 0xf4u) {
        const uint8_t second = bytes[1];
        if (second == 0 || !is_continuation(second)) return 0;
        const uint8_t third = bytes[2];
        if (third == 0 || !is_continuation(third)) return 0;
        const uint8_t fourth = bytes[3];
        if (fourth == 0 || !is_continuation(fourth)) return 0;
        const uint32_t value = ((uint32_t)(first & 0x07u) << 18) |
                               ((uint32_t)(second & 0x3fu) << 12) |
                               ((uint32_t)(third & 0x3fu) << 6) |
                               (uint32_t)(fourth & 0x3fu);
        if (value < 0x10000u || value > 0x10ffffu) return 0;
        *codepoint = value;
        *consumed = 4;
        return 1;
    }

    return 0;
}

int autarsys_utf8_next_code(const char *text, uint8_t *code, size_t *consumed) {
    if (text == 0 || code == 0 || consumed == 0 || text[0] == '\0') return 0;

    uint32_t codepoint = 0;
    if (!decode_utf8(text, &codepoint, consumed)) {
        *code = AUTARSYS_CHAR_QUESTION;
        *consumed = 1;
        return 1;
    }

    *code = autarsys_code_from_unicode(codepoint);
    return 1;
}
