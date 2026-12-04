#include <autarsys/charset.h>
#include <autarsys/font.h>
#include <autarsys/framebuffer.h>
#include <autarsys/graphics.h>
#include <autarsys/terminal.h>

#define CELL_LOGICAL_WIDTH   (AUTARSYS_FONT_WIDTH + 1u)
#define CELL_LOGICAL_HEIGHT  (AUTARSYS_FONT_HEIGHT + 1u)
#define CELL_WIDTH_PHYSICAL  ((uint64_t)CELL_LOGICAL_WIDTH * AUTARSYS_PIXEL_SCALE)
#define CELL_HEIGHT_PHYSICAL ((uint64_t)CELL_LOGICAL_HEIGHT * AUTARSYS_PIXEL_SCALE)

static uint64_t cursor_column;
static uint64_t cursor_row;
static uint64_t columns;
static uint64_t rows;
/* The last cell has been drawn; wrap only when another cell is requested. */
static int wrap_pending;
static autarsys_color_t foreground = AUTARSYS_COLOR_WHITE;
static uint32_t input_buffer[AUTARSYS_TERMINAL_INPUT_CAPACITY];
struct input_cell_position {
    uint64_t column, row;
    int visible;
    int wrap_pending;
};
static struct input_cell_position input_positions[AUTARSYS_TERMINAL_INPUT_CAPACITY];
static size_t input_length;
static int ready;

static void draw_character(uint64_t column, uint64_t row, uint8_t code) {
    if (column >= columns || row >= rows) return;
    const uint8_t *glyph = font5x8_get(code);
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
    wrap_pending = 0;
    ready = 1;
    terminal_clear();
    return 1;
}

void terminal_clear(void) {
    cursor_column = 0;
    cursor_row = 0;
    wrap_pending = 0;
    input_length = 0;
    framebuffer_clear(graphics_color_to_rgb(AUTARSYS_COLOR_BLACK));
}

void terminal_set_foreground(autarsys_color_t color) {
    if (color >= AUTARSYS_COLOR_COUNT) return;
    foreground = color;
}

static void advance_visual_row(void) {
    cursor_column = 0;
    wrap_pending = 0;
    if (cursor_row + 1u < rows) {
        ++cursor_row;
    } else {
        framebuffer_scroll_up(CELL_HEIGHT_PHYSICAL,
                              graphics_color_to_rgb(AUTARSYS_COLOR_BLACK));
        for (size_t i = 0; i < input_length; ++i) {
            if (!input_positions[i].visible) continue;
            if (input_positions[i].row == 0) {
                input_positions[i].visible = 0;
            } else {
                --input_positions[i].row;
            }
        }
        cursor_row = rows - 1u;
    }
}

static void advance_logical_line(void) {
    /* A pending wrap already denotes the next visual row. */
    advance_visual_row();
}

static void prepare_cell(void) {
    if (wrap_pending) advance_visual_row();
}

static void draw_and_advance(uint8_t code) {
    prepare_cell();
    draw_character(cursor_column, cursor_row, code);
    if (cursor_column + 1u == columns) {
        wrap_pending = 1;
    } else {
        ++cursor_column;
    }
}

static void put_code(uint8_t code, int preserve_input) {
    if (!ready) return;

    switch (code) {
        case AUTARSYS_CHAR_NUL:
        case AUTARSYS_CHAR_DEL:
        case AUTARSYS_CHAR_ESC:
            return;
        case AUTARSYS_CHAR_LF:
            advance_logical_line();
            if (!preserve_input) input_length = 0;
            return;
        case AUTARSYS_CHAR_CR:
            if (!preserve_input) input_length = 0;
            cursor_column = 0;
            wrap_pending = 0;
            return;
        case AUTARSYS_CHAR_BACKSPACE:
            if (!preserve_input) input_length = 0;
            if (wrap_pending) {
                wrap_pending = 0;
            } else if (cursor_column > 0) {
                --cursor_column;
            } else if (cursor_row > 0) {
                --cursor_row;
                cursor_column = columns - 1u;
            } else {
                return;
            }
            draw_character(cursor_column, cursor_row, AUTARSYS_CHAR_SPACE);
            return;
        case AUTARSYS_CHAR_TAB:
            for (unsigned i = 0; i < 4; ++i) put_code(AUTARSYS_CHAR_SPACE, preserve_input);
            return;
        default:
            break;
    }

    if (!preserve_input) input_length = 0;
    draw_and_advance(code);
}

void terminal_put_char(uint8_t code) {
    put_code(code, 0);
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

static void write_marker(const char *marker) {
    while (*marker != '\0') {
        uint8_t code;
        size_t consumed;
        if (!autarsys_utf8_next_code(marker, &code, &consumed)) return;
        put_code(code, 1);
        marker += consumed;
    }
    put_code(AUTARSYS_CHAR_SPACE, 1);
}

static void write_marked(const char *marker, const char *text, int append_lf) {
    if (!ready || text == 0) return;
    if (cursor_column != 0 || wrap_pending) advance_logical_line();
    write_marker(marker);

    while (*text != '\0') {
        uint8_t code;
        size_t consumed;
        if (!autarsys_utf8_next_code(text, &code, &consumed)) return;
        put_code(code, 1);
        text += consumed;
        if (code == AUTARSYS_CHAR_LF && *text != '\0') write_marker(marker);
    }

    if (append_lf) put_code(AUTARSYS_CHAR_LF, 1);
}

static void begin_console_line(void) {
    if (cursor_column != 0 || wrap_pending) advance_logical_line();
    write_marker("<>");
}

void terminal_write_console_codepoints_line(const uint32_t *codepoints,
                                            size_t length) {
    if (!ready || (codepoints == 0 && length != 0)) return;
    begin_console_line();
    for (size_t i = 0; i < length; ++i) {
        const uint8_t code = autarsys_code_from_unicode(codepoints[i]);
        put_code(code, 1);
        if (code == AUTARSYS_CHAR_LF && i + 1u < length) write_marker("<>");
    }
    put_code(AUTARSYS_CHAR_LF, 1);
}

void terminal_write_console_codes_line(const uint8_t *codes, size_t length) {
    if (!ready || (codes == 0 && length != 0)) return;
    begin_console_line();
    for (size_t i = 0; i < length; ++i) {
        put_code(codes[i], 1);
        if (codes[i] == AUTARSYS_CHAR_LF && i + 1u < length) write_marker("<>");
    }
    put_code(AUTARSYS_CHAR_LF, 1);
}

void terminal_write_system(const char *text) {
    write_marked("<Autarsys>", text, 0);
}

void terminal_write_system_line(const char *text) {
    write_marked("<Autarsys>", text, 1);
}

void terminal_write_console(const char *text) {
    write_marked("<>", text, 0);
}

void terminal_write_console_line(const char *text) {
    write_marked("<>", text, 1);
}

void terminal_begin_input(void) {
    if (!ready) return;
    if (cursor_column != 0 || wrap_pending) advance_logical_line();
    input_length = 0;
    write_marker("<User>");
}

bool terminal_input_character(uint32_t codepoint) {
    if (!ready || input_length >= AUTARSYS_TERMINAL_INPUT_CAPACITY) return false;

    uint8_t code;
    if (!autarsys_try_code_from_unicode(codepoint, &code)) return false;
    if (code < AUTARSYS_CHAR_A && code != AUTARSYS_CHAR_SPACE) return false;

    prepare_cell();
    input_buffer[input_length] = codepoint;
    input_positions[input_length] = (struct input_cell_position) {
        .column = cursor_column, .row = cursor_row, .visible = 1,
        .wrap_pending = 0
    };
    ++input_length;
    draw_and_advance(code);
    return true;
}

static void finish_input_line(void) {
    if (!ready) return;
    input_length = 0;
    advance_logical_line();
}

void terminal_input_line_break(void) {
    if (!ready || input_length >= AUTARSYS_TERMINAL_INPUT_CAPACITY) return;

    input_buffer[input_length] = '\n';
    input_positions[input_length] = (struct input_cell_position) {
        .column = cursor_column, .row = cursor_row, .visible = 1,
        .wrap_pending = wrap_pending
    };
    ++input_length;
    advance_logical_line();
}

bool terminal_input_submit(uint32_t *destination, size_t capacity, size_t *length) {
    if (!ready || length == 0 || (input_length != 0 && destination == 0) ||
        capacity < input_length) return false;

    for (size_t i = 0; i < input_length; ++i) destination[i] = input_buffer[i];
    *length = input_length;
    const int already_advanced = input_length != 0 &&
        input_buffer[input_length - 1u] == '\n';
    input_length = 0;
    if (!already_advanced) advance_logical_line();
    return true;
}

void terminal_input_enter(void) {
    finish_input_line();
}

void terminal_input_backspace(void) {
    if (!ready || input_length == 0) return;

    if (input_buffer[input_length - 1u] == '\n') {
        --input_length;
        const struct input_cell_position position = input_positions[input_length];
        if (position.visible) {
            cursor_column = position.column;
            cursor_row = position.row;
            wrap_pending = position.wrap_pending;
        }
        return;
    }

    uint8_t removed_code;
    if (!autarsys_try_code_from_unicode(input_buffer[input_length - 1u],
                                        &removed_code) ||
        (removed_code < AUTARSYS_CHAR_A &&
         removed_code != AUTARSYS_CHAR_SPACE)) {
        input_length = 0;
        return;
    }

    --input_length;
    const struct input_cell_position position = input_positions[input_length];
    if (position.visible) {
        cursor_column = position.column;
        cursor_row = position.row;
        wrap_pending = 0;
        draw_character(cursor_column, cursor_row, AUTARSYS_CHAR_SPACE);
    }
}
