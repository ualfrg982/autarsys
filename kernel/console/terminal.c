#include <autarsys/charset.h>
#include <autarsys/font.h>
#include <autarsys/framebuffer.h>
#include <autarsys/graphics.h>
#include <autarsys/terminal.h>

#define CELL_LOGICAL_WIDTH  (AUTARSYS_FONT_WIDTH + 1u)
#define CELL_LOGICAL_HEIGHT (AUTARSYS_FONT_HEIGHT + 1u)
#define CELL_WIDTH_PHYSICAL  ((uint64_t)CELL_LOGICAL_WIDTH * AUTARSYS_PIXEL_SCALE)
#define CELL_HEIGHT_PHYSICAL ((uint64_t)CELL_LOGICAL_HEIGHT * AUTARSYS_PIXEL_SCALE)

static uint64_t cursor_column;
static uint64_t cursor_row;
static uint64_t columns;
static uint64_t rows;
static autarsys_color_t foreground = AUTARSYS_COLOR_WHITE;
static uint32_t input_buffer[AUTARSYS_TERMINAL_INPUT_CAPACITY];
static size_t input_length;
static int ready;

static void draw_character(uint64_t column, uint64_t row, uint8_t code) {
    const uint8_t *glyph = font5x7_get(code);
    const uint64_t origin_x = column * CELL_WIDTH_PHYSICAL;
    const uint64_t origin_y = row * CELL_HEIGHT_PHYSICAL;
    const uint32_t foreground_rgb = graphics_color_to_rgb(foreground);
    const uint32_t background_rgb = graphics_color_to_rgb(AUTARSYS_COLOR_BLACK);

    for (uint64_t y = 0; y < CELL_LOGICAL_HEIGHT; ++y) {
        for (uint64_t x = 0; x < CELL_LOGICAL_WIDTH; ++x) {
            uint32_t color = background_rgb;
            if (x < AUTARSYS_FONT_WIDTH && y < AUTARSYS_FONT_HEIGHT) {
                const uint8_t mask = (uint8_t)(1u << (AUTARSYS_FONT_WIDTH - 1u - x));
                if ((glyph[y] & mask) != 0) color = foreground_rgb;
            }
            framebuffer_fill_rect(
                origin_x + x * AUTARSYS_PIXEL_SCALE,
                origin_y + y * AUTARSYS_PIXEL_SCALE,
                AUTARSYS_PIXEL_SCALE, AUTARSYS_PIXEL_SCALE, color);
        }
    }
}

int terminal_init(void) {
    const uint64_t width = framebuffer_width();
    const uint64_t height = framebuffer_height();
    if (width < CELL_WIDTH_PHYSICAL || height < CELL_HEIGHT_PHYSICAL) return 0;
    columns = width / CELL_WIDTH_PHYSICAL;
    rows = height / CELL_HEIGHT_PHYSICAL;
    cursor_column = 0;
    cursor_row = 0;
    ready = 1;
    terminal_clear();
    return 1;
}

void terminal_clear(void) {
    cursor_column = 0;
    cursor_row = 0;
    input_length = 0;
    framebuffer_clear(graphics_color_to_rgb(AUTARSYS_COLOR_BLACK));
}

void terminal_set_foreground(autarsys_color_t color) {
    if (color >= AUTARSYS_COLOR_COUNT) return;
    foreground = color;
}

static void advance_visual_row(void) {
    cursor_column = 0;
    ++cursor_row;
    /* Scrolling is deferred; clear the screen at the bottom. */
    if (cursor_row >= rows) {
        framebuffer_clear(graphics_color_to_rgb(AUTARSYS_COLOR_BLACK));
        cursor_row = 0;
        input_length = 0;
    }
}

static void advance_logical_line(void) {
    advance_visual_row();
    input_length = 0;
}

static void draw_and_advance(uint8_t code) {
    draw_character(cursor_column, cursor_row, code);
    ++cursor_column;
    if (cursor_column >= columns) advance_visual_row();
}

void terminal_put_char(uint8_t code) {
    if (!ready) return;

    switch (code) {
        case AUTARSYS_CHAR_NUL:
        case AUTARSYS_CHAR_DEL:
        case AUTARSYS_CHAR_ESC:
            return;
        case AUTARSYS_CHAR_LF:
            advance_logical_line();
            return;
        case AUTARSYS_CHAR_CR:
            input_length = 0;
            cursor_column = 0;
            return;
        case AUTARSYS_CHAR_BACKSPACE:
            input_length = 0;
            if (cursor_column > 0) --cursor_column;
            draw_character(cursor_column, cursor_row, AUTARSYS_CHAR_SPACE);
            return;
        case AUTARSYS_CHAR_TAB:
            for (unsigned i = 0; i < 4; ++i) {
                terminal_put_char(AUTARSYS_CHAR_SPACE);
            }
            return;
        default:
            break;
    }

    /* Generic text output is outside the keyboard-editable line. */
    input_length = 0;
    draw_and_advance(code);
}

void terminal_write_codes(const uint8_t *codes, size_t length) {
    if (!ready || codes == 0) return;
    for (size_t i = 0; i < length; ++i) terminal_put_char(codes[i]);
}

void terminal_write(const char *text) {
    if (!ready || text == 0) return;
    while (*text != '\0') {
        uint8_t code;
        size_t consumed;
        if (!autarsys_utf8_next_code(text, &code, &consumed)) return;
        terminal_put_char(code);
        text += consumed;
    }
}

void terminal_write_line(const char *text) {
    terminal_write(text);
    terminal_put_char(AUTARSYS_CHAR_LF);
}

bool terminal_input_character(uint32_t codepoint) {
    if (!ready || input_length >= AUTARSYS_TERMINAL_INPUT_CAPACITY) return false;

    uint8_t code;
    if (!autarsys_try_code_from_unicode(codepoint, &code)) return false;
    if (code < AUTARSYS_CHAR_A && code != AUTARSYS_CHAR_SPACE) return false;

    input_buffer[input_length++] = codepoint;
    draw_and_advance(code);
    return true;
}

void terminal_input_enter(void) {
    if (!ready) return;
    advance_logical_line();
}

void terminal_input_backspace(void) {
    if (!ready || input_length == 0) return;

    uint8_t removed_code;
    if (!autarsys_try_code_from_unicode(input_buffer[input_length - 1u],
                                        &removed_code) ||
        (removed_code < AUTARSYS_CHAR_A &&
         removed_code != AUTARSYS_CHAR_SPACE)) {
        input_length = 0;
        return;
    }

    --input_length;
    if (cursor_column > 0) {
        --cursor_column;
    } else if (cursor_row > 0) {
        --cursor_row;
        cursor_column = columns - 1u;
    } else {
        /* Recover safely if an external cursor operation desynchronised us. */
        input_length = 0;
        return;
    }

    draw_character(cursor_column, cursor_row, AUTARSYS_CHAR_SPACE);
}
