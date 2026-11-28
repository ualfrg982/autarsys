#include <stdint.h>
#include <autarsys/interrupts.h>

#define IDT_INTERRUPT_GATE 0x8Eu

struct idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t attributes;
    uint16_t offset_middle;
    uint32_t offset_high;
    uint32_t reserved;
} __attribute__((packed));

struct idtr {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

_Static_assert(sizeof(struct idt_entry) == 16, "x86-64 IDT entries are 16 bytes");

static struct idt_entry idt[INTERRUPT_VECTOR_COUNT] __attribute__((aligned(16)));
static uint16_t code_selector;

static void set_gate(uint8_t vector, interrupt_handler_t handler) {
    const uint64_t address = (uint64_t)(uintptr_t)handler;
    struct idt_entry *entry = &idt[vector];
    entry->offset_low = (uint16_t)address;
    entry->selector = code_selector;
    entry->ist = 0;
    entry->attributes = IDT_INTERRUPT_GATE;
    entry->offset_middle = (uint16_t)(address >> 16);
    entry->offset_high = (uint32_t)(address >> 32);
    entry->reserved = 0;
}

void idt_init(void) {
    __asm__ volatile ("mov %%cs, %0" : "=r"(code_selector));
    for (uint16_t vector = 0; vector < INTERRUPT_VECTOR_COUNT; ++vector) {
        set_gate((uint8_t)vector, interrupt_default_entry);
    }
    idt_load();
}

int idt_set_handler(uint8_t vector, interrupt_handler_t handler) {
    if (handler == 0) return 0;
    set_gate(vector, handler);
    return 1;
}

void idt_load(void) {
    const struct idtr descriptor = {
        .limit = (uint16_t)(sizeof(idt) - 1u),
        .base = (uint64_t)(uintptr_t)idt
    };
    __asm__ volatile ("lidt %0" : : "m"(descriptor) : "memory");
}
