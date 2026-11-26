#include <stdint.h>
#include <autarsys/serial.h>

#define COM1 0x3F8

static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init(void) {
    outb(COM1 + 1, 0x00); /* Disable UART interrupts. */
    outb(COM1 + 3, 0x80); /* Enable divisor latch. */
    outb(COM1 + 0, 0x03); /* 38400 baud divisor. */
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03); /* 8 data bits, no parity, one stop bit. */
    outb(COM1 + 2, 0xC7); /* Enable FIFO. */
    outb(COM1 + 4, 0x0B); /* Set DTR, RTS and OUT2. */
}

void serial_write_char(char c) {
    /* A bounded wait avoids hanging forever if no UART is present. */
    for (uint32_t tries = 0; tries < 1000000; ++tries) {
        if ((inb(COM1 + 5) & 0x20u) != 0u) {
            outb(COM1, (uint8_t)c);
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
