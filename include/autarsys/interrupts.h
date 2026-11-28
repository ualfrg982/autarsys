#ifndef AUTARSYS_INTERRUPTS_H
#define AUTARSYS_INTERRUPTS_H

#include <stdint.h>

#define INTERRUPT_VECTOR_COUNT 256u
#define IRQ1_KEYBOARD_VECTOR 0x21u

typedef void (*interrupt_handler_t)(void);

void idt_init(void);
int idt_set_handler(uint8_t vector, interrupt_handler_t handler);
void idt_load(void);

void interrupt_default_entry(void);
void keyboard_irq1_entry(void);
void keyboard_irq1_handler(void);

#endif
