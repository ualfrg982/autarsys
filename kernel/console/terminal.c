#include <autarsys/terminal.h>
#include <autarsys/framebuffer.h>
#include <autarsys/font.h>

#define CELL_WIDTH  6u
#define CELL_HEIGHT 8u

static uint64_t cursor_column;
static uint64_t cursor_row;
static uint64_t columns;
static uint64_t rows;
static uint32_t foreground = COLOR_WHITE;
static uint32_t background = COLOR_BLACK;
static int ready;

static void draw_character(uint64_t column, uint64_t row, char character) {
    const uint8_t *glyph = font5x7_get(character);
    const uint64_t origin_x = column * CELL_WIDTH;
    const uint64_t origin_y = row * CELL_HEIGHT;
    for (uint64_t y = 0; y < FONT_HEIGHT; ++y) {
        for (uint64_t x = 0; x < FONT_WIDTH; ++x) {
            const uint8_t mask = (uint8_t)(1u << (FONT_WIDTH - 1u - x));
            framebuffer_put_pixel(origin_x + x, origin_y + y,
                                  (glyph[y] & mask) ? foreground : background);
        }
        framebuffer_put_pixel(origin_x + FONT_WIDTH, origin_y + y, background);
    }
    for (uint64_t x = 0; x < CELL_WIDTH; ++x) {
        framebuffer_put_pixel(origin_x + x, origin_y + FONT_HEIGHT, background);
    }
}

int terminal_init(void) {
    const uint64_t width = framebuffer_width();
    const uint64_t height = framebuffer_height();
    if (width < CELL_WIDTH || height < CELL_HEIGHT) return 0;
    columns = width / CELL_WIDTH;
    rows = height / CELL_HEIGHT;
    cursor_column = 0;
    cursor_row = 0;
    ready = 1;
    terminal_clear(background);
    return 1;
}

void terminal_clear(uint32_t new_background) {
    background = new_background;
    cursor_column = 0;
    cursor_row = 0;
    framebuffer_clear(background);
}

void terminal_set_colors(uint32_t new_foreground, uint32_t new_background) {
    foreground = new_foreground;
    background = new_background;
}

static void advance_line(void) {
    cursor_column = 0;
    ++cursor_row;
    /* Scrolling is intentionally deferred. Clear at the bottom for now. */
    if (cursor_row >= rows) {
        framebuffer_clear(background);
        cursor_row = 0;
    }
}

void terminal_write(const char *text) {
    if (!ready || text == 0) return;
    while (*text != '\0') {
        const char c = *text++;
        if (c == '\n') {
            advance_line();
            continue;
        }
        if (c == '\r') {
            cursor_column = 0;
            continue;
        }
        if (c == '\t') {
            for (unsigned i = 0; i < 4; ++i) terminal_write(" ");
            continue;
        }
        if (c == '\b') {
            if (cursor_column > 0) --cursor_column;
            draw_character(cursor_column, cursor_row, ' ');
            continue;
        }
        draw_character(cursor_column, cursor_row, c);
        ++cursor_column;
        if (cursor_column >= columns) advance_line();
    }
}

void terminal_write_line(const char *text) {
    terminal_write(text);
    terminal_write("\n");
}
