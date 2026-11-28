#include <autarsys/io.h>
#include <autarsys/ps2.h>

#define PS2_DATA_PORT    0x60u
#define PS2_STATUS_PORT  0x64u
#define PS2_COMMAND_PORT 0x64u
#define PS2_STATUS_OUTPUT_FULL 0x01u
#define PS2_STATUS_INPUT_FULL  0x02u
#define PS2_STATUS_AUXILIARY   0x20u
#define PS2_WAIT_LIMIT 100000u
#define PS2_FLUSH_LIMIT 32u

static int wait_input_empty(void) {
    for (uint32_t i = 0; i < PS2_WAIT_LIMIT; ++i) {
        if ((io_in8(PS2_STATUS_PORT) & PS2_STATUS_INPUT_FULL) == 0) return 1;
    }
    return 0;
}

static int wait_output_full(void) {
    for (uint32_t i = 0; i < PS2_WAIT_LIMIT; ++i) {
        if ((io_in8(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL) != 0) return 1;
    }
    return 0;
}

static int controller_read(uint8_t *value) {
    for (uint32_t i = 0; i < PS2_FLUSH_LIMIT; ++i) {
        if (!wait_output_full()) return 0;
        const uint8_t status = io_in8(PS2_STATUS_PORT);
        if ((status & PS2_STATUS_OUTPUT_FULL) == 0) continue;
        const uint8_t data = io_in8(PS2_DATA_PORT);
        if ((status & PS2_STATUS_AUXILIARY) != 0) continue;
        *value = data;
        return 1;
    }
    return 0;
}

static int controller_command(uint8_t command) {
    if (!wait_input_empty()) return 0;
    io_out8(PS2_COMMAND_PORT, command);
    return 1;
}

static int controller_write(uint8_t value) {
    if (!wait_input_empty()) return 0;
    io_out8(PS2_DATA_PORT, value);
    return 1;
}

int ps2_keyboard_init(void) {
    if (!controller_command(0xADu)) return 0; /* Disable first port. */

    uint32_t drained = 0;
    while ((io_in8(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL) != 0 &&
           drained < PS2_FLUSH_LIMIT) {
        (void)io_in8(PS2_DATA_PORT);
        ++drained;
    }
    if ((io_in8(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL) != 0) return 0;

    uint8_t config;
    if (!controller_command(0x20u) || !controller_read(&config)) return 0;
    config = (uint8_t)((config | 0x41u) & (uint8_t)~0x10u);
    /* Bit 0 enables IRQ1, bit 6 enables Set 2 -> Set 1 translation,
       and bit 4 keeps the first-port clock enabled. */
    if (!controller_command(0x60u) || !controller_write(config)) return 0;
    if (!controller_command(0xAEu)) return 0; /* Re-enable first port. */
    return 1;
}

int ps2_keyboard_read_scancode(uint8_t *scancode) {
    if (scancode == 0) return 0;
    const uint8_t status = io_in8(PS2_STATUS_PORT);
    if ((status & PS2_STATUS_OUTPUT_FULL) == 0 ||
        (status & PS2_STATUS_AUXILIARY) != 0) return 0;
    *scancode = io_in8(PS2_DATA_PORT);
    return 1;
}
