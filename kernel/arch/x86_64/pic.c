#include <autarsys/io.h>
#include <autarsys/pic.h>

#define PIC1_COMMAND 0x20u
#define PIC1_DATA    0x21u
#define PIC2_COMMAND 0xA0u
#define PIC2_DATA    0xA1u
#define PIC_EOI      0x20u

void pic_init(void) {
    io_out8(PIC1_COMMAND, 0x11u);
    io_wait();
    io_out8(PIC2_COMMAND, 0x11u);
    io_wait();
    io_out8(PIC1_DATA, 0x20u);
    io_wait();
    io_out8(PIC2_DATA, 0x28u);
    io_wait();
    io_out8(PIC1_DATA, 0x04u);
    io_wait();
    io_out8(PIC2_DATA, 0x02u);
    io_wait();
    io_out8(PIC1_DATA, 0x01u);
    io_wait();
    io_out8(PIC2_DATA, 0x01u);
    io_wait();
    pic_set_mask(0xFFFFu);
}

void pic_set_mask(uint16_t mask) {
    io_out8(PIC1_DATA, (uint8_t)mask);
    io_out8(PIC2_DATA, (uint8_t)(mask >> 8));
}

void pic_unmask_irq(uint8_t irq) {
    if (irq >= 16u) return;
    const uint16_t mask = (uint16_t)io_in8(PIC1_DATA) |
                          ((uint16_t)io_in8(PIC2_DATA) << 8);
    uint16_t new_mask = (uint16_t)(mask & (uint16_t)~(1u << irq));
    if (irq >= 8u) new_mask = (uint16_t)(new_mask & (uint16_t)~(1u << 2));
    pic_set_mask(new_mask);
}

void pic_mask_irq(uint8_t irq) {
    if (irq >= 16u) return;
    const uint16_t mask = (uint16_t)io_in8(PIC1_DATA) |
                          ((uint16_t)io_in8(PIC2_DATA) << 8);
    pic_set_mask((uint16_t)(mask | (uint16_t)(1u << irq)));
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8u && irq < 16u) io_out8(PIC2_COMMAND, PIC_EOI);
    if (irq < 16u) io_out8(PIC1_COMMAND, PIC_EOI);
}
