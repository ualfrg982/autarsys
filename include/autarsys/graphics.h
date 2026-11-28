#ifndef AUTARSYS_GRAPHICS_H
#define AUTARSYS_GRAPHICS_H

#include <stdint.h>

/* Physical pixels per logical Autarsys UI pixel. */
#define AUTARSYS_PIXEL_SCALE 2u

#define AUTARSYS_COLOR_COUNT 8u

typedef uint8_t autarsys_color_t;

enum autarsys_color {
    AUTARSYS_COLOR_BLACK = 0,
    AUTARSYS_COLOR_WHITE = 1,
    AUTARSYS_COLOR_RED = 2,
    AUTARSYS_COLOR_GREEN = 3,
    AUTARSYS_COLOR_BLUE = 4,
    AUTARSYS_COLOR_YELLOW = 5,
    AUTARSYS_COLOR_MAGENTA = 6,
    AUTARSYS_COLOR_CYAN = 7
};

/* Invalid palette indices resolve to black. */
uint32_t graphics_color_to_rgb(autarsys_color_t color);

#endif
