#include <autarsys/charset.h>
#include <autarsys/font.h>

static uint8_t replacement_code(void) {
    return AUTARSYS_CHAR_QUESTION;
}

int autarsys_try_code_from_unicode(uint32_t codepoint, uint8_t *code) {
    if (code == 0) return 0;
    if (codepoint >= 'A' && codepoint <= 'Z') {
        *code = (uint8_t)(AUTARSYS_CHAR_A + (codepoint - 'A') * 2u);
        return 1;
    }
    if (codepoint >= 'a' && codepoint <= 'z') {
        *code = (uint8_t)(AUTARSYS_CHAR_LOWER_A + (codepoint - 'a') * 2u);
        return 1;
    }
    if (codepoint >= '1' && codepoint <= '8') {
        *code = (uint8_t)(AUTARSYS_CHAR_DIGIT_1 + (codepoint - '1'));
        return 1;
    }

#define MAP_CODE(unicode, glyph) \
    case unicode: *code = (uint8_t)(glyph); return 1
    switch (codepoint) {
        MAP_CODE(0x0000, AUTARSYS_CHAR_NUL);
        MAP_CODE(0x0008, AUTARSYS_CHAR_BACKSPACE);
        MAP_CODE(0x0009, AUTARSYS_CHAR_TAB);
        MAP_CODE(0x000a, AUTARSYS_CHAR_LF);
        MAP_CODE(0x000d, AUTARSYS_CHAR_CR);
        MAP_CODE(0x001b, AUTARSYS_CHAR_ESC);
        MAP_CODE(0x007f, AUTARSYS_CHAR_DEL);
        MAP_CODE(' ', AUTARSYS_CHAR_SPACE);
        MAP_CODE('9', AUTARSYS_CHAR_DIGIT_9);
        MAP_CODE('0', AUTARSYS_CHAR_DIGIT_0);
        MAP_CODE('.', AUTARSYS_CHAR_PERIOD);
        MAP_CODE(',', AUTARSYS_CHAR_COMMA);
        MAP_CODE(':', AUTARSYS_CHAR_COLON);
        MAP_CODE(';', AUTARSYS_CHAR_SEMICOLON);
        MAP_CODE('-', AUTARSYS_CHAR_HYPHEN);
        MAP_CODE('_', AUTARSYS_CHAR_UNDERSCORE);
        MAP_CODE('<', AUTARSYS_CHAR_LESS_THAN);
        MAP_CODE('>', AUTARSYS_CHAR_GREATER_THAN);
        MAP_CODE('(', AUTARSYS_CHAR_LEFT_PAREN);
        MAP_CODE(')', AUTARSYS_CHAR_RIGHT_PAREN);
        MAP_CODE('[', AUTARSYS_CHAR_LEFT_BRACKET);
        MAP_CODE(']', AUTARSYS_CHAR_RIGHT_BRACKET);
        MAP_CODE('{', AUTARSYS_CHAR_LEFT_BRACE);
        MAP_CODE('}', AUTARSYS_CHAR_RIGHT_BRACE);
        MAP_CODE('/', AUTARSYS_CHAR_SLASH);
        MAP_CODE('\\', AUTARSYS_CHAR_BACKSLASH);
        MAP_CODE('\'', AUTARSYS_CHAR_APOSTROPHE);
        MAP_CODE('"', AUTARSYS_CHAR_QUOTATION_MARK);
        MAP_CODE('*', AUTARSYS_CHAR_ASTERISK);
        MAP_CODE('+', AUTARSYS_CHAR_PLUS);
        MAP_CODE('=', AUTARSYS_CHAR_EQUALS);
        MAP_CODE('^', AUTARSYS_CHAR_CARET);
        MAP_CODE('$', AUTARSYS_CHAR_DOLLAR);
        MAP_CODE('&', AUTARSYS_CHAR_AMPERSAND);
        MAP_CODE('%', AUTARSYS_CHAR_PERCENT);
        MAP_CODE('@', AUTARSYS_CHAR_AT);
        MAP_CODE('|', AUTARSYS_CHAR_VERTICAL_LINE);
        MAP_CODE('#', AUTARSYS_CHAR_HASH);
        MAP_CODE('!', AUTARSYS_CHAR_EXCLAMATION);
        MAP_CODE('?', AUTARSYS_CHAR_QUESTION);
        MAP_CODE(0x00d1, AUTARSYS_CHAR_NTILDE);
        MAP_CODE(0x00f1, AUTARSYS_CHAR_LOWER_NTILDE);
        MAP_CODE(0x00c7, AUTARSYS_CHAR_C_CEDILLA);
        MAP_CODE(0x00e7, AUTARSYS_CHAR_LOWER_C_CEDILLA);
        MAP_CODE(0x00c1, AUTARSYS_CHAR_A_ACUTE);
        MAP_CODE(0x00e1, AUTARSYS_CHAR_LOWER_A_ACUTE);
        MAP_CODE(0x00c9, AUTARSYS_CHAR_E_ACUTE);
        MAP_CODE(0x00e9, AUTARSYS_CHAR_LOWER_E_ACUTE);
        MAP_CODE(0x00cd, AUTARSYS_CHAR_I_ACUTE);
        MAP_CODE(0x00ed, AUTARSYS_CHAR_LOWER_I_ACUTE);
        MAP_CODE(0x00d3, AUTARSYS_CHAR_O_ACUTE);
        MAP_CODE(0x00f3, AUTARSYS_CHAR_LOWER_O_ACUTE);
        MAP_CODE(0x00da, AUTARSYS_CHAR_U_ACUTE);
        MAP_CODE(0x00fa, AUTARSYS_CHAR_LOWER_U_ACUTE);
        MAP_CODE(0x00dc, AUTARSYS_CHAR_U_UMLAUT);
        MAP_CODE(0x00fc, AUTARSYS_CHAR_LOWER_U_UMLAUT);
        MAP_CODE(0x00a1, AUTARSYS_CHAR_INVERTED_EXCLAMATION);
        MAP_CODE(0x00bf, AUTARSYS_CHAR_INVERTED_QUESTION);
        MAP_CODE(0x00d7, AUTARSYS_CHAR_MULTIPLICATION);
        MAP_CODE(0x00b0, AUTARSYS_CHAR_DEGREE);
        MAP_CODE(0x20ac, AUTARSYS_CHAR_EURO);
        MAP_CODE(0x00a2, AUTARSYS_CHAR_CENT);
        MAP_CODE(0x00ac, AUTARSYS_CHAR_NOT);
        MAP_CODE(0x2665, AUTARSYS_CHAR_HEART);
        MAP_CODE(0x263b, AUTARSYS_CHAR_SMILEY);
        default: return 0;
    }
#undef MAP_CODE
}

uint8_t autarsys_code_from_unicode(uint32_t codepoint) {
    uint8_t code;
    return autarsys_try_code_from_unicode(codepoint, &code)
        ? code : replacement_code();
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
