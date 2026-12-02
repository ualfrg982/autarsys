#include <stdint.h>
#include <autarsys/io.h>
#include <autarsys/reboot.h>

#define I8042_STATUS_PORT 0x64u
#define I8042_COMMAND_PORT 0x64u
#define I8042_COMMAND_RESET_CPU 0xFEu
#define I8042_WAIT_LIMIT 100000u

struct idt_register {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

static void triple_fault_reset(void) __attribute__((noreturn));

static void triple_fault_reset(void) {
    const struct idt_register empty_idt = {0, 0};
    __asm__ volatile ("lidt %0\n\tint3" : : "m"(empty_idt) : "memory");
    __builtin_unreachable();
}

void system_reboot(void) {
    __asm__ volatile ("cli" : : : "memory");

    for (uint32_t attempt = 0; attempt < I8042_WAIT_LIMIT; ++attempt) {
        if ((io_in8(I8042_STATUS_PORT) & 0x02u) == 0) {
            io_out8(I8042_COMMAND_PORT, I8042_COMMAND_RESET_CPU);
            break;
        }
        __asm__ volatile ("pause");
    }

    /* Give the controller a short bounded interval to assert reset. */
    for (volatile uint32_t delay = 0; delay < I8042_WAIT_LIMIT; ++delay) {
        __asm__ volatile ("pause");
    }

    triple_fault_reset();
}
