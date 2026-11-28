#include <stdint.h>
#include <autarsys/io.h>
#include <autarsys/serial.h>

#define COM1 0x3F8

void serial_init(void) {
    io_out8(COM1 + 1, 0x00); /* Disable UART interrupts. */
    io_out8(COM1 + 3, 0x80); /* Enable divisor latch. */
    io_out8(COM1 + 0, 0x03); /* 38400 baud divisor. */
    io_out8(COM1 + 1, 0x00);
    io_out8(COM1 + 3, 0x03); /* 8 data bits, no parity, one stop bit. */
    io_out8(COM1 + 2, 0xC7); /* Enable FIFO. */
    io_out8(COM1 + 4, 0x0B); /* Set DTR, RTS and OUT2. */
}

void serial_write_char(char c) {
    /* A bounded wait avoids hanging forever if no UART is present. */
    for (uint32_t tries = 0; tries < 1000000; ++tries) {
        if ((io_in8(COM1 + 5) & 0x20u) != 0u) {
            io_out8(COM1, (uint8_t)c);
            return;
        }
    }
}

void serial_write(const char *text) {
    if (text == 0) return;
    while (*text != '\0') {
        if (*text == '\n') serial_write_char('\r');
        serial_write_char(*text++);
    }
}
