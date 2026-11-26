#include <autarsys/font.h>

/* Compact 5x7 bitmap font. Lowercase is intentionally rendered as uppercase
 * for this first boot milestone; a fuller font can be added later. */
static const uint8_t glyph_space[7] = {0, 0, 0, 0, 0, 0, 0};
static const uint8_t glyph_question[7] = {14, 17, 1, 2, 4, 0, 4};
static const uint8_t glyph_dot[7] = {0, 0, 0, 0, 0, 6, 6};
static const uint8_t glyph_comma[7] = {0, 0, 0, 0, 6, 6, 4};
static const uint8_t glyph_colon[7] = {0, 6, 6, 0, 6, 6, 0};
static const uint8_t glyph_dash[7] = {0, 0, 0, 31, 0, 0, 0};
static const uint8_t glyph_slash[7] = {1, 2, 2, 4, 8, 8, 16};
static const uint8_t glyph_exclaim[7] = {4, 4, 4, 4, 4, 0, 4};
static const uint8_t glyph_underscore[7] = {0, 0, 0, 0, 0, 0, 31};
static const uint8_t glyph_equal[7] = {0, 31, 0, 31, 0, 0, 0};
static const uint8_t glyph_lparen[7] = {2, 4, 8, 8, 8, 4, 2};
static const uint8_t glyph_rparen[7] = {8, 4, 2, 2, 2, 4, 8};
static const uint8_t glyph_gt[7] = {16, 8, 4, 2, 4, 8, 16};
static const uint8_t glyph_lt[7] = {1, 2, 4, 8, 4, 2, 1};
static const uint8_t glyph_hash[7] = {10, 31, 10, 10, 31, 10, 0};
static const uint8_t glyph_plus[7] = {0, 4, 4, 31, 4, 4, 0};

static const uint8_t letters[26][7] = {
    {14,17,17,31,17,17,17}, /* A */ {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14}, /* C */ {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31}, /* E */ {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, /* G */ {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14}, /* I */ {7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17}, /* K */ {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, /* M */ {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14}, /* O */ {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13}, /* Q */ {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, /* S */ {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14}, /* U */ {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10}, /* W */ {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, /* Y */ {31,1,2,4,8,16,31}
};

static const uint8_t digits[10][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31}, {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14}
};

const uint8_t *font5x7_get(char character) {
    if (character >= 'a' && character <= 'z') character = (char)(character - 'a' + 'A');
    if (character >= 'A' && character <= 'Z') return letters[(unsigned)(character - 'A')];
    if (character >= '0' && character <= '9') return digits[(unsigned)(character - '0')];
    switch (character) {
        case ' ': return glyph_space;
        case '?': return glyph_question;
        case '.': return glyph_dot;
        case ',': return glyph_comma;
        case ':': return glyph_colon;
        case '-': return glyph_dash;
        case '/': return glyph_slash;
        case '!': return glyph_exclaim;
        case '_': return glyph_underscore;
        case '=': return glyph_equal;
        case '(': return glyph_lparen;
        case ')': return glyph_rparen;
        case '>': return glyph_gt;
        case '<': return glyph_lt;
        case '#': return glyph_hash;
        case '+': return glyph_plus;
        default: return glyph_question;
    }
}
