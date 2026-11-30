#include <autarsys/framebuffer.h>

static struct framebuffer fb;
static int fb_ready = 0;

static uint32_t scale_channel(uint8_t value, uint8_t mask_size, uint8_t shift) {
    if (mask_size == 0 || mask_size > 8 || shift >= 32) return 0;
    const uint32_t max_value = (1u << mask_size) - 1u;
    const uint32_t scaled = ((uint32_t)value * max_value + 127u) / 255u;
    return scaled << shift;
}

static uint32_t pack_rgb(uint32_t rgb) {
    const uint8_t red = (uint8_t)((rgb >> 16) & 0xffu);
    const uint8_t green = (uint8_t)((rgb >> 8) & 0xffu);
    const uint8_t blue = (uint8_t)(rgb & 0xffu);
    return scale_channel(red, fb.red_mask_size, fb.red_mask_shift) |
           scale_channel(green, fb.green_mask_size, fb.green_mask_shift) |
           scale_channel(blue, fb.blue_mask_size, fb.blue_mask_shift);
}

int framebuffer_init(const struct limine_framebuffer *source) {
    if (source == 0 || source->address == 0) return 0;
    if (source->bpp != 32 || source->memory_model != LIMINE_FRAMEBUFFER_RGB) return 0;
    if (source->width == 0 || source->height == 0 || source->pitch < source->width * 4u) return 0;
    if (source->red_mask_size == 0 || source->green_mask_size == 0 || source->blue_mask_size == 0) return 0;

    fb.address = (volatile uint8_t *)source->address;
    fb.width = source->width;
    fb.height = source->height;
    fb.pitch = source->pitch;
    fb.bpp = source->bpp;
    fb.red_mask_size = source->red_mask_size;
    fb.red_mask_shift = source->red_mask_shift;
    fb.green_mask_size = source->green_mask_size;
    fb.green_mask_shift = source->green_mask_shift;
    fb.blue_mask_size = source->blue_mask_size;
    fb.blue_mask_shift = source->blue_mask_shift;
    fb_ready = 1;
    return 1;
}

void framebuffer_put_pixel(uint64_t x, uint64_t y, uint32_t rgb) {
    if (!fb_ready || x >= fb.width || y >= fb.height) return;
    volatile uint32_t *pixel = (volatile uint32_t *)(fb.address + y * fb.pitch + x * 4u);
    *pixel = pack_rgb(rgb);
}

void framebuffer_fill_rect(uint64_t x, uint64_t y, uint64_t width,
                           uint64_t height, uint32_t rgb) {
    if (!fb_ready || width == 0 || height == 0 || x >= fb.width || y >= fb.height) return;
    if (width > fb.width - x) width = fb.width - x;
    if (height > fb.height - y) height = fb.height - y;

    const uint32_t pixel_value = pack_rgb(rgb);
    for (uint64_t row_index = 0; row_index < height; ++row_index) {
        volatile uint32_t *row =
            (volatile uint32_t *)(fb.address + (y + row_index) * fb.pitch);
        for (uint64_t column = 0; column < width; ++column) {
            row[x + column] = pixel_value;
        }
    }
}

void framebuffer_clear(uint32_t rgb) {
    if (!fb_ready) return;
    const uint32_t pixel_value = pack_rgb(rgb);
    for (uint64_t y = 0; y < fb.height; ++y) {
        volatile uint32_t *row = (volatile uint32_t *)(fb.address + y * fb.pitch);
        for (uint64_t x = 0; x < fb.width; ++x) row[x] = pixel_value;
    }
}

void framebuffer_scroll_up(uint64_t pixel_rows, uint32_t rgb) {
    if (!fb_ready || pixel_rows == 0) return;
    if (pixel_rows >= fb.height) {
        framebuffer_clear(rgb);
        return;
    }

    /* Copy top-to-bottom: destination rows precede the overlapping source. */
    for (uint64_t y = 0; y < fb.height - pixel_rows; ++y) {
        volatile uint8_t *destination = fb.address + y * fb.pitch;
        volatile uint8_t *source = fb.address + (y + pixel_rows) * fb.pitch;
        for (uint64_t x = 0; x < fb.width; ++x) {
            for (uint64_t byte = 0; byte < sizeof(uint32_t); ++byte) {
                destination[x * sizeof(uint32_t) + byte] =
                    source[x * sizeof(uint32_t) + byte];
            }
        }
    }

    framebuffer_fill_rect(0, fb.height - pixel_rows, fb.width, pixel_rows, rgb);
}

uint64_t framebuffer_width(void) { return fb_ready ? fb.width : 0; }
uint64_t framebuffer_height(void) { return fb_ready ? fb.height : 0; }
