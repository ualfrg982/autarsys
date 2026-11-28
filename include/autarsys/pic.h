#ifndef AUTARSYS_PIC_H
#define AUTARSYS_PIC_H

#include <stdint.h>

void pic_init(void);
void pic_set_mask(uint16_t mask);
void pic_mask_irq(uint8_t irq);
void pic_unmask_irq(uint8_t irq);
void pic_send_eoi(uint8_t irq);

#endif
