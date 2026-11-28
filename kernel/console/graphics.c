#include <autarsys/graphics.h>

static const uint32_t color_palette[AUTARSYS_COLOR_COUNT] = {
    [AUTARSYS_COLOR_BLACK] = 0x000000u,
    [AUTARSYS_COLOR_WHITE] = 0xffffffu,
    [AUTARSYS_COLOR_RED] = 0xff0000u,
    [AUTARSYS_COLOR_GREEN] = 0x00ff00u,
    [AUTARSYS_COLOR_BLUE] = 0x0000ffu,
    [AUTARSYS_COLOR_YELLOW] = 0xffff00u,
    [AUTARSYS_COLOR_MAGENTA] = 0xff00ffu,
    [AUTARSYS_COLOR_CYAN] = 0x00ffffu
};

uint32_t graphics_color_to_rgb(autarsys_color_t color) {
    if (color >= AUTARSYS_COLOR_COUNT) return color_palette[AUTARSYS_COLOR_BLACK];
    return color_palette[color];
}
