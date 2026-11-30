#ifndef AUTARSYS_FRAMEBUFFER_H
#define AUTARSYS_FRAMEBUFFER_H

#include <stdint.h>
#include <limine.h>

struct framebuffer {
    volatile uint8_t *address;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint16_t bpp;
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;
};

int framebuffer_init(const struct limine_framebuffer *source);
void framebuffer_clear(uint32_t rgb);
void framebuffer_put_pixel(uint64_t x, uint64_t y, uint32_t rgb);
void framebuffer_fill_rect(uint64_t x, uint64_t y, uint64_t width,
                           uint64_t height, uint32_t rgb);
/* Move visible pixels up by pixel_rows, then clear the exposed bottom area. */
void framebuffer_scroll_up(uint64_t pixel_rows, uint32_t rgb);
uint64_t framebuffer_width(void);
uint64_t framebuffer_height(void);

#endif
